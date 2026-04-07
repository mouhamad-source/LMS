#include "LMD/splite.h"

#include <random>
namespace i3 {
    namespace LMS {
        split::split(std::vector<std::uint8_t>& cipher_text, std::uint64_t password)
            : password(password)
        {
            if (cipher_text.size() != 32)
                throw std::invalid_argument("plain_text must be 256 bits (32 bytes)");
            this->cipher_text = cipher_text;
            decryption();
            spilt();
        }

        void split::decryption() {
            if (this->cipher_text.size() != 32) {
                throw std::runtime_error("Cipher text must be 32 bytes (256 bits).");
            }

            std::mt19937_64 rng(password);
            std::vector<std::uint8_t> plain(this->cipher_text); // Create a copy of the input ciphertext
            for (size_t i = 0; i < plain.size(); ++i) {
                plain[i] ^= static_cast<std::uint8_t>((rng() >> ((i % 8) * 8)) & 0xFF);
            }
            this->cipher_text = plain;
        }

        void split::spilt() {

            if (this->cipher_text.size() != 32) {
                throw std::invalid_argument("Final text must be 256 bits (32 bytes).");
            }

            // Extract cipher_text (first 16 bytes)
            plain_text.assign(this->cipher_text.begin(), this->cipher_text.begin() + 16);
            // Extract tag (last 16 bytes)
            tag.assign(this->cipher_text.begin() + 16, this->cipher_text.end());
        }

        std::vector<std::uint8_t> split::GetTag() {
            return tag;
        }

        std::vector<std::uint8_t> split::GetCipher_text() {
            return plain_text;
        }

    }
}