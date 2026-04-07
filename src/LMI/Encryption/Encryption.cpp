#include "Encryption/Encryption.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/err.h>
#include <openssl/bio.h>
#include <openssl/buffer.h>
namespace i3 {
    namespace LMS {
        // --- Constructor / Destructor ---
        Encryptor::Encryptor() {}
        Encryptor::~Encryptor() {}

        // --- Key Initialization Helpers ---
        void Encryptor::initAESKey() {
            if (!aesKey_.empty()) return;
            // Fixed AES key (32 bytes) – for demo only.
            const std::uint8_t fixedKey[32] = {
                0x1F, 0x2E, 0x3D, 0x4C, 0x5B, 0x6A, 0x79, 0x88,
                0x97, 0xA6, 0xB5, 0xC4, 0xD3, 0xE2, 0xF1, 0x00,
                0x0F, 0x1E, 0x2D, 0x3C, 0x4B, 0x5A, 0x69, 0x78,
                0x87, 0x96, 0xA5, 0xB4, 0xC3, 0xD2, 0xE1, 0xF0
            };
            aesKey_.assign(fixedKey, fixedKey + 32);
            // Obfuscate by XOR each byte with 0x5A.
            for (auto& byte : aesKey_) {
                byte ^= 0x5A;
            }
        }

        void Encryptor::initAESIV() {
            if (!aesIV_.empty()) return;
            // Fixed IV (16 bytes) – for demo only.
            const std::uint8_t fixedIV[16] = {
                0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22,
                0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00
            };
            aesIV_.assign(fixedIV, fixedIV + 16);
            // Obfuscate IV via XOR with 0x3C.
            for (auto& byte : aesIV_) {
                byte ^= 0x3C;
            }
        }

        void Encryptor::initHMACKey() {
            if (!hmacKey_.empty()) return;
            if (aesKey_.empty()) initAESKey();
            // Derive HMAC key by copying AES key and then XOR with 0xA5.
            hmacKey_ = aesKey_;
            for (auto& byte : hmacKey_) {
                byte ^= 0xA5;
            }
        }

        // --- Packing Helpers ---
        void Encryptor::packUint16(std::vector<std::uint8_t>& buffer, std::uint16_t value) const {
            buffer.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFF));
            buffer.push_back(static_cast<std::uint8_t>(value & 0xFF));
        }

        void Encryptor::packUint32(std::vector<std::uint8_t>& buffer, std::uint32_t value) const {
            buffer.push_back(static_cast<std::uint8_t>((value >> 24) & 0xFF));
            buffer.push_back(static_cast<std::uint8_t>((value >> 16) & 0xFF));
            buffer.push_back(static_cast<std::uint8_t>((value >> 8) & 0xFF));
            buffer.push_back(static_cast<std::uint8_t>(value & 0xFF));
        }

        // --- Base64 Encode Helper ---
        std::string Encryptor::base64Encode(const std::vector<std::uint8_t>& data) const {
            BIO* bio = BIO_new(BIO_s_mem());
            BIO* b64 = BIO_new(BIO_f_base64());
            BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);  // no newlines
            bio = BIO_push(b64, bio);
            BIO_write(bio, data.data(), static_cast<int>(data.size()));
            BIO_flush(bio);
            BUF_MEM* bufferPtr;
            BIO_get_mem_ptr(bio, &bufferPtr);
            std::string encoded(bufferPtr->data, bufferPtr->length);
            BIO_free_all(bio);
            return encoded;
        }

        // --- Advanced Envelope Packing ---
        std::string Encryptor::packAndEncode(const std::vector<std::uint8_t>& iv,
            const std::vector<std::uint8_t>& cipherText,
            const std::vector<std::uint8_t>& hmacSig) const
        {
            std::vector<std::uint8_t> envelope;
            // Magic header: "EDAT"
            const char magic[4] = { 'E', 'D', 'A', 'T' };
            envelope.insert(envelope.end(), magic, magic + 4);
            // Version: 0x01
            envelope.push_back(0x01);
            // IV length (2 bytes)
            packUint16(envelope, static_cast<std::uint16_t>(iv.size()));
            // IV data
            envelope.insert(envelope.end(), iv.begin(), iv.end());
            // Ciphertext length (4 bytes)
            packUint32(envelope, static_cast<std::uint32_t>(cipherText.size()));
            // Ciphertext data
            envelope.insert(envelope.end(), cipherText.begin(), cipherText.end());
            // HMAC length (2 bytes)
            packUint16(envelope, static_cast<std::uint16_t>(hmacSig.size()));
            // HMAC data
            envelope.insert(envelope.end(), hmacSig.begin(), hmacSig.end());
            // Base64 encode the envelope
            return base64Encode(envelope);
        }

        // --- Core Encryption Function ---
        std::string Encryptor::encrypt(const std::string& plainText) {
            // Ensure keys are set
            initAESKey();
            initAESIV();
            initHMACKey();

            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (!ctx)
                throw std::runtime_error("Failed to create EVP_CIPHER_CTX");

            // Initialize AES-256-CBC encryption
            if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, aesKey_.data(), aesIV_.data()) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptInit_ex failed");
            }

            int blockSize = EVP_CIPHER_block_size(EVP_aes_256_cbc());
            std::vector<std::uint8_t> cipherBuffer(plainText.size() + blockSize);
            int outLen1 = 0;
            if (EVP_EncryptUpdate(ctx,
                cipherBuffer.data(),
                &outLen1,
                reinterpret_cast<const unsigned char*>(plainText.data()),
                static_cast<int>(plainText.size())) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptUpdate failed");
            }
            int outLen2 = 0;
            if (EVP_EncryptFinal_ex(ctx, cipherBuffer.data() + outLen1, &outLen2) != 1) {
                EVP_CIPHER_CTX_free(ctx);
                throw std::runtime_error("EVP_EncryptFinal_ex failed");
            }
            EVP_CIPHER_CTX_free(ctx);
            cipherBuffer.resize(outLen1 + outLen2);

            // Compute HMAC-SHA256 over the ciphertext
            unsigned int hmacLength = 0;
            unsigned char hmacBuffer[EVP_MAX_MD_SIZE] = { 0 };
            if (!HMAC(EVP_sha256(), hmacKey_.data(), static_cast<int>(hmacKey_.size()),
                cipherBuffer.data(), cipherBuffer.size(), hmacBuffer, &hmacLength))
                throw std::runtime_error("HMAC computation failed");
            std::vector<std::uint8_t> hmacSig(hmacBuffer, hmacBuffer + hmacLength);

            // Build and return the envelope.
            return packAndEncode(aesIV_, cipherBuffer, hmacSig);
        }
    }
}