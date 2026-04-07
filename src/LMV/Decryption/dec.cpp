#include  "dec.h"
#include <sstream>
#include <stdexcept>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/err.h>
#include <openssl/bio.h>
#include <openssl/buffer.h>
#include <cstring>

namespace i3 {
    namespace LMS {
        Decryptor::Decryptor() {}
        Decryptor::~Decryptor() {}

        // --- Key Initialization Helpers (same logic as Encryptor) ---
        void Decryptor::initAESKey() {
            if (!aesKey_.empty()) return;
            const std::uint8_t fixedKey[32] = {
                0x1F, 0x2E, 0x3D, 0x4C, 0x5B, 0x6A, 0x79, 0x88,
                0x97, 0xA6, 0xB5, 0xC4, 0xD3, 0xE2, 0xF1, 0x00,
                0x0F, 0x1E, 0x2D, 0x3C, 0x4B, 0x5A, 0x69, 0x78,
                0x87, 0x96, 0xA5, 0xB4, 0xC3, 0xD2, 0xE1, 0xF0
            };
            aesKey_.assign(fixedKey, fixedKey + 32);
            for (auto& byte : aesKey_) {
                byte ^= 0x5A;
            }
        }

        void Decryptor::initAESIV() {
            if (!aesIV_.empty()) return;
            const std::uint8_t fixedIV[16] = {
                0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22,
                0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00
            };
            aesIV_.assign(fixedIV, fixedIV + 16);
            for (auto& byte : aesIV_) {
                byte ^= 0x3C;
            }
        }

        void Decryptor::initHMACKey() {
            if (!hmacKey_.empty()) return;
            if (aesKey_.empty()) initAESKey();
            hmacKey_ = aesKey_;
            for (auto& byte : hmacKey_) {
                byte ^= 0xA5;
            }
        }

        // --- Base64 Decode Helper ---
        std::vector<std::uint8_t> Decryptor::base64Decode(const std::string& encodedData) const {
            BIO* bio = BIO_new_mem_buf(encodedData.data(), static_cast<int>(encodedData.size()));
            BIO* b64 = BIO_new(BIO_f_base64());
            BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
            bio = BIO_push(b64, bio);
            std::vector<std::uint8_t> decoded(encodedData.size());
            int decodedLen = BIO_read(bio, decoded.data(), static_cast<int>(encodedData.size()));
            if (decodedLen < 0) {
                BIO_free_all(bio);
                throw std::runtime_error("Base64 decoding failed");
            }
            decoded.resize(decodedLen);
            BIO_free_all(bio);
            return decoded;
        }

        // --- Unpack Helpers ---
        std::uint16_t Decryptor::unpackUint16(const std::vector<std::uint8_t>& buffer, size_t offset) const {
            return (static_cast<std::uint16_t>(buffer[offset]) << 8) |
                static_cast<std::uint16_t>(buffer[offset + 1]);
        }

        std::uint32_t Decryptor::unpackUint32(const std::vector<std::uint8_t>& buffer, size_t offset) const {
            return (static_cast<std::uint32_t>(buffer[offset]) << 24) |
                (static_cast<std::uint32_t>(buffer[offset + 1]) << 16) |
                (static_cast<std::uint32_t>(buffer[offset + 2]) << 8) |
                static_cast<std::uint32_t>(buffer[offset + 3]);
        }

        // --- Decode and Unpack Envelope ---
        void Decryptor::decodeAndUnpack(const std::string& encodedBlob,
            std::vector<std::uint8_t>& outIv,
            std::vector<std::uint8_t>& outCipherText,
            std::vector<std::uint8_t>& outHMAC) const
        {
            std::vector<std::uint8_t> blob = base64Decode(encodedBlob);
            size_t offset = 0;
            // Check magic header "EDAT"
            if (blob.size() < 4)
                throw std::runtime_error("Invalid blob size");
            if (std::string(blob.begin(), blob.begin() + 4) != "EDAT")
                throw std::runtime_error("Invalid magic header");
            offset += 4;
            // Version (1 byte)
            std::uint8_t version = blob[offset++];
            if (version != 0x01)
                throw std::runtime_error("Unsupported version");
            // IV length (2 bytes)
            if (offset + 2 > blob.size())
                throw std::runtime_error("Blob truncated (IV length)");
            std::uint16_t ivLen = unpackUint16(blob, offset);
            offset += 2;
            if (offset + ivLen > blob.size())
                throw std::runtime_error("Blob truncated (IV data)");
            outIv.assign(blob.begin() + offset, blob.begin() + offset + ivLen);
            offset += ivLen;
            // Ciphertext length (4 bytes)
            if (offset + 4 > blob.size())
                throw std::runtime_error("Blob truncated (ciphertext length)");
            std::uint32_t cipherLen = unpackUint32(blob, offset);
            offset += 4;
            if (offset + cipherLen > blob.size())
                throw std::runtime_error("Blob truncated (ciphertext data)");
            outCipherText.assign(blob.begin() + offset, blob.begin() + offset + cipherLen);
            offset += cipherLen;
            // HMAC length (2 bytes)
            if (offset + 2 > blob.size())
                throw std::runtime_error("Blob truncated (HMAC length)");
            std::uint16_t hmacLen = unpackUint16(blob, offset);
            offset += 2;
            if (offset + hmacLen > blob.size())
                throw std::runtime_error("Blob truncated (HMAC data)");
            outHMAC.assign(blob.begin() + offset, blob.begin() + offset + hmacLen);
            offset += hmacLen;
            // Extra bytes (if any) are ignored.
        }

        // --- Core Decryption Function ---
        std::string Decryptor::decrypt(const std::string& mergedData) {
            // Initialize keys.
            initAESKey();
            initAESIV();
            initHMACKey();

            std::vector<std::uint8_t> extractedIV;
            std::vector<std::uint8_t> extractedCipherText;
            std::vector<std::uint8_t> extractedHMAC;
            decodeAndUnpack(mergedData, extractedIV, extractedCipherText, extractedHMAC);

            // Recompute HMAC over the ciphertext.
            unsigned int expectedHmacLen = 0;
            unsigned char expectedHmac[EVP_MAX_MD_SIZE] = { 0 };
            if (!HMAC(EVP_sha256(), hmacKey_.data(), static_cast<int>(hmacKey_.size()),
                extractedCipherText.data(), extractedCipherText.size(),
                expectedHmac, &expectedHmacLen))
                throw std::runtime_error("HMAC computation failed");

            if (extractedHMAC.size() != expectedHmacLen ||
                CRYPTO_memcmp(extractedHMAC.data(), expectedHmac, expectedHmacLen) != 0)
                throw std::runtime_error("HMAC verification failed: Data may have been tampered with");

            // Proceed with decryption using AES-256-CBC.
            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (!ctx)
                throw std::runtime_error("Failed to create EVP_CIPHER_CTX");

            if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, aesKey_.data(), extractedIV.data()) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptInit_ex failed");
            }

            std::vector<std::uint8_t> plainBuffer(extractedCipherText.size());
            int plainLen1 = 0;
            if (EVP_DecryptUpdate(ctx,
                plainBuffer.data(),
                &plainLen1,
                extractedCipherText.data(),
                static_cast<int>(extractedCipherText.size())) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptUpdate failed");
            }
            int plainLen2 = 0;
            if (EVP_DecryptFinal_ex(ctx, plainBuffer.data() + plainLen1, &plainLen2) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_DecryptFinal_ex failed");
            }
            EVP_CIPHER_CTX_free(ctx);
            plainBuffer.resize(plainLen1 + plainLen2);
            return std::string(plainBuffer.begin(), plainBuffer.end());
        }
    }
}