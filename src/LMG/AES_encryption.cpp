
#include "LME/AES_encryption.h"
#include <openssl/evp.h>
#include <openssl/err.h>
#include <cstring>
#include <stdexcept>
namespace MouSoun {
    namespace LMS {
        Encryption::Encryption(std::vector<std::uint8_t>& key, std::vector<std::uint8_t>& iv) : key(key), iv(iv) {
            if (key.size() != 32) {
                throw std::invalid_argument("Key must be 256 bits (32 bytes)");
            }
            if (iv.size() != 16) {
                throw std::invalid_argument("IV must be 128 bits (16 bytes)");
            }
        }

        Encryption::~Encryption() {
            OPENSSL_cleanse(key.data(), key.size());
            OPENSSL_cleanse(iv.data(), iv.size());
            OPENSSL_cleanse(plain_text.data(), plain_text.size());
            OPENSSL_cleanse(cipher_text.data(), cipher_text.size());
            OPENSSL_cleanse(tag.data(), tag.size());
        }

        std::vector<std::uint8_t> Encryption::Getcipher_text() {
            return cipher_text;
        }

        std::vector<std::uint8_t> Encryption::Gettag() {
            return tag;
        }

        void Encryption::set_plain_text(std::vector<std::uint8_t>& plain_text) {
            if (plain_text.size() != 16) {
                throw std::invalid_argument("Plain text must be 128 bits (16 bytes)");
            }
            this->plain_text = plain_text;
        }

        void Encryption::make_encryption() {
            if (plain_text.empty()) {
                throw std::runtime_error("Plain text is not set");
            }

            EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
            if (ctx == nullptr) {
                throw std::runtime_error("Failed to create EVP_CIPHER_CTX");
            }

            try {
                if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) {
                    throw std::runtime_error("Failed to initialize AES-GCM");
                }

                if (EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), iv.data()) != 1) {
                    throw std::runtime_error("Failed to set key and IV");
                }

                cipher_text.resize(plain_text.size());
                int out_len = 0;
                if (EVP_EncryptUpdate(ctx, cipher_text.data(), &out_len, plain_text.data(), plain_text.size()) != 1) {
                    throw std::runtime_error("Failed to encrypt plaintext");
                }

                int final_len = 0;
                if (EVP_EncryptFinal_ex(ctx, cipher_text.data() + out_len, &final_len) != 1) {
                    throw std::runtime_error("Failed to finalize encryption");
                }

                cipher_text.resize(out_len + final_len);

                tag.resize(16);
                if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag.data()) != 1) {
                    throw std::runtime_error("Failed to get GCM tag");
                }
            }
            catch (...) {
                EVP_CIPHER_CTX_free(ctx);
                throw;
            }

            EVP_CIPHER_CTX_free(ctx);
        }
    }
}
