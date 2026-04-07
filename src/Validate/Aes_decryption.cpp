#include "LMD/Aes_decryption.h"
#include <openssl/evp.h>
#include <stdexcept>
#include <cstring>
namespace i3 {
    namespace LMS {
        // Constructor
        decryption::decryption(std::vector<std::uint8_t> key, std::vector<std::uint8_t> iv) : key(key), iv(iv) {
            if (key.size() != 32) { // 256 bits = 32 bytes
                throw std::invalid_argument("Key must be 256 bits (32 bytes).");
            }
            if (iv.size() != 16) { // 128 bits = 16 bytes
                throw std::invalid_argument("IV must be 128 bits (16 bytes).");
            }
        }

        // Set the tag
        void decryption::SetTag(std::vector<std::uint8_t> tag) {
            if (tag.size() != 16) { // 128 bits = 16 bytes
                throw std::invalid_argument("Tag must be 128 bits (16 bytes).");
            }
            this->tag = tag;
        }

        // Set the cipher text
        void decryption::Setcipher(std::vector<std::uint8_t> cipher) {
            if (cipher.size() != 16) { // 128 bits = 16 bytes
                throw std::invalid_argument("Cipher text must be 128 bits (16 bytes).");
            }
            this->cipehr_text = cipher;
        }

        // Get the plain text after decryption
        std::vector<std::uint8_t> decryption::GetPlain() {
            // Ensure decryption has been performed
            if (plain_text.empty()) {
                make_decryption();
            }
            return plain_text;
        }

        // Destructor to securely clean up sensitive data
        decryption::~decryption() {
            std::memset(key.data(), 0, key.size());
            std::memset(iv.data(), 0, iv.size());
            std::memset(cipehr_text.data(), 0, cipehr_text.size());
            std::memset(tag.data(), 0, tag.size());
            std::memset(plain_text.data(), 0, plain_text.size());
        }

        // Perform the decryption
        void decryption::make_decryption() {
            if (cipehr_text.empty() || tag.empty()) {
                throw std::runtime_error("Cipher text or tag not set.");
            }

            plain_text.resize(16); // 128 bits = 16 bytes

            // Initialize OpenSSL context
            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (!ctx) {
                throw std::runtime_error("Failed to create EVP_CIPHER_CTX.");
            }

            try {
                // Initialize decryption operation (AES-256-GCM)
                if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) {
                    throw std::runtime_error("Failed to initialize AES-GCM decryption.");
                }

                // Set key and IV
                if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), iv.data()) != 1) {
                    throw std::runtime_error("Failed to set key and IV.");
                }

                // Provide the cipher text for decryption
                int out_len = 0;
                if (EVP_DecryptUpdate(ctx, plain_text.data(), &out_len, cipehr_text.data(), cipehr_text.size()) != 1) {
                    throw std::runtime_error("Decryption failed during EVP_DecryptUpdate.");
                }

                // Set the expected GCM tag
                if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tag.data()) != 1) {
                    throw std::runtime_error("Failed to set GCM tag.");
                }

                // Finalize the decryption
                if (EVP_DecryptFinal_ex(ctx, plain_text.data() + out_len, &out_len) <= 0) {
                    throw std::runtime_error("Decryption failed: Authentication check failed.");
                }

            }
            catch (...) {
                EVP_CIPHER_CTX_free(ctx);
                throw;
            }

            // Clean up
            EVP_CIPHER_CTX_free(ctx);
        }
    }
}