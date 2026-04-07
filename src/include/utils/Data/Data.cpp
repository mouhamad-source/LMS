#include "utils/Data/Data.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>

// AES-256-GCM parameters.
namespace {
    constexpr int AES_KEY_LENGTH = 32; // 256 bits.
    constexpr int AES_IV_LENGTH = 12; // 96-bit IV recommended for GCM.
    constexpr int AES_TAG_LENGTH = 16; // 128-bit tag.

    // For demonstration only: static key (DO NOT hard-code in production).
    const unsigned char STATIC_KEY[AES_KEY_LENGTH] = {
        0x60, 0x3d, 0xeb, 0x10, 0x15, 0xca, 0x71, 0xbe,
        0x2b, 0x73, 0xae, 0xf0, 0x85, 0x7d, 0x77, 0x81,
        0x1f, 0x35, 0x2c, 0x07, 0x3b, 0x61, 0x08, 0xd7,
        0x2d, 0x98, 0x10, 0xa3, 0x09, 0x14, 0xdf, 0xf4
    };
}

namespace i3 {
    namespace LMS {
        void SecureData::setTokenInfo(const std::string& licenseToken,
            std::uint16_t startTime,
            std::uint16_t expirationTime,
            int identifier,
            std::uint64_t serverIdentifier)
        {
            tokenData_.licenseToken = licenseToken;
            tokenData_.startTime = startTime;
            tokenData_.expirationTime = expirationTime;
            tokenData_.identifier = identifier;
            tokenData_.serverIdentifier = serverIdentifier;
        }

        std::string SecureData::getObfuscatedData() {
            // Serialize token into a plain text string.
            std::string serializedToken = serializeToken();
            // Encrypt (obfuscate) the serialized token.
            return performEncryption(serializedToken);
        }

        Token SecureData::getToken(const std::string& obfuscationStr) {
            // Convert the hex string back to binary data.
            std::vector<unsigned char> cipherData = hexToBytes(obfuscationStr);
            // Decrypt the data.
            std::string decryptedText = performDecryption(cipherData);
            // Deserialize the string to reconstruct the Token.
            return deserializeToken(decryptedText);
        }

        //
        // Private Methods
        //

        // Serialize the Token structure into a pipe-delimited string.
        // Format: licenseToken|startTime|expirationTime|identifier|serverIdentifier
        std::string SecureData::serializeToken() const {
            std::ostringstream oss;
            oss << tokenData_.licenseToken << '|'
                << tokenData_.startTime << '|'
                << tokenData_.expirationTime << '|'
                << tokenData_.identifier << '|'
                << tokenData_.serverIdentifier;
            return oss.str();
        }

        // Deserialize a pipe-delimited string back into a Token structure.
        Token SecureData::deserializeToken(const std::string& serializedToken) const {
            Token token{};
            std::istringstream iss(serializedToken);
            std::string field;

            if (std::getline(iss, field, '|'))
                token.licenseToken = field;
            else
                throw std::runtime_error("Token deserialization error: missing licenseToken");

            if (std::getline(iss, field, '|'))
                token.startTime = static_cast<std::uint16_t>(std::stoul(field));
            else
                throw std::runtime_error("Token deserialization error: missing startTime");

            if (std::getline(iss, field, '|'))
                token.expirationTime = static_cast<std::uint16_t>(std::stoul(field));
            else
                throw std::runtime_error("Token deserialization error: missing expirationTime");

            if (std::getline(iss, field, '|'))
                token.identifier = std::stoi(field);
            else
                throw std::runtime_error("Token deserialization error: missing identifier");

            if (std::getline(iss, field, '|'))
                token.serverIdentifier = std::stoull(field);
            else
                throw std::runtime_error("Token deserialization error: missing serverIdentifier");

            return token;
        }

        // Encrypt the plain text using AES-256-GCM.
        // Output format: hex(IV || ciphertext || tag)
        std::string SecureData::performEncryption(const std::string& plainText) const {
            // Generate a random IV.
            unsigned char iv[AES_IV_LENGTH];
            if (RAND_bytes(iv, sizeof(iv)) != 1) {
                throw std::runtime_error("Failed to generate IV");
            }

            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (!ctx)
                throw std::runtime_error("Failed to create EVP context");

            int ret = EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptInit_ex failed");
            }

            ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, AES_IV_LENGTH, nullptr);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("Failed to set IV length");
            }

            ret = EVP_EncryptInit_ex(ctx, nullptr, nullptr, STATIC_KEY, iv);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptInit_ex (key/iv) failed");
            }

            // Encrypt the plain text.
            std::vector<unsigned char> ciphertext(plainText.size());
            int outLen = 0;

            ret = EVP_EncryptUpdate(ctx,
                ciphertext.data(),
                &outLen,
                reinterpret_cast<const unsigned char*>(plainText.data()),
                static_cast<int>(plainText.size()));
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptUpdate failed");
            }
            int ciphertextLen = outLen;

            ret = EVP_EncryptFinal_ex(ctx, ciphertext.data() + outLen, &outLen);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptFinal_ex failed");
            }
            ciphertextLen += outLen;

            // Retrieve the GCM tag.
            unsigned char tag[AES_TAG_LENGTH];
            ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, AES_TAG_LENGTH, tag);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("Failed to get GCM tag");
            }

            EVP_CIPHER_CTX_free(ctx);

            // Combine IV + ciphertext + tag.
            std::vector<unsigned char> combined;
            combined.insert(combined.end(), iv, iv + AES_IV_LENGTH);
            combined.insert(combined.end(), ciphertext.begin(), ciphertext.begin() + ciphertextLen);
            combined.insert(combined.end(), tag, tag + AES_TAG_LENGTH);

            // Convert combined byte array to hex string.
            return bytesToHex(combined.data(), combined.size());
        }

        // Decrypt the cipherData (IV || ciphertext || tag) using AES-256-GCM.
        std::string SecureData::performDecryption(const std::vector<unsigned char>& cipherData) const {
            if (cipherData.size() < (AES_IV_LENGTH + AES_TAG_LENGTH))
                throw std::runtime_error("Cipher data is too short");

            // Extract IV, tag, and ciphertext.
            const unsigned char* iv = cipherData.data();
            const unsigned char* tag = cipherData.data() + cipherData.size() - AES_TAG_LENGTH;
            const unsigned char* ciphertext = cipherData.data() + AES_IV_LENGTH;
            size_t ciphertextLen = cipherData.size() - AES_IV_LENGTH - AES_TAG_LENGTH;

            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (!ctx)
                throw std::runtime_error("Failed to create EVP context");

            int ret = EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptInit_ex failed");
            }

            ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, AES_IV_LENGTH, nullptr);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("Failed to set IV length");
            }

            ret = EVP_DecryptInit_ex(ctx, nullptr, nullptr, STATIC_KEY, iv);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptInit_ex (set key/iv) failed");
            }

            std::vector<unsigned char> plainText(ciphertextLen);
            int outLen = 0;

            ret = EVP_DecryptUpdate(ctx,
                plainText.data(),
                &outLen,
                ciphertext,
                static_cast<int>(ciphertextLen));
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptUpdate failed");
            }
            int plainTextLen = outLen;

            // Set expected tag value.
            ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, AES_TAG_LENGTH, const_cast<unsigned char*>(tag));
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("Failed to set expected tag");
            }

            ret = EVP_DecryptFinal_ex(ctx, plainText.data() + outLen, &outLen);
            if (ret != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("Decryption failed: data is not authentic");
            }
            plainTextLen += outLen;

            EVP_CIPHER_CTX_free(ctx);
            return std::string(reinterpret_cast<char*>(plainText.data()), plainTextLen);
        }

        // Convert binary data into a hex string.
        std::string SecureData::bytesToHex(const unsigned char* data, size_t length) const {
            std::ostringstream oss;
            oss << std::hex << std::setfill('0');
            for (size_t i = 0; i < length; ++i)
                oss << std::setw(2) << static_cast<unsigned int>(data[i]);
            return oss.str();
        }

        // Convert a hex string back into a vector of bytes.
        std::vector<unsigned char> SecureData::hexToBytes(const std::string& hexStr) const {
            if (hexStr.length() % 2 != 0)
                throw std::runtime_error("Hex string has an invalid length");

            std::vector<unsigned char> bytes;
            bytes.reserve(hexStr.length() / 2);

            for (size_t i = 0; i < hexStr.length(); i += 2) {
                std::string byteStr = hexStr.substr(i, 2);
                unsigned char byte = static_cast<unsigned char>(std::stoul(byteStr, nullptr, 16));
                bytes.push_back(byte);
            }
            return bytes;
        }
    }
}
