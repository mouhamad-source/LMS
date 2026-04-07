#include <stdexcept>
#include <algorithm>
#include <random>
#include <cstring>

#include "utils/Random/Generation.h"

#include "LME/AES_encryption.h"
#include "LME/make_encryption.h"
namespace MouSoun {
    namespace LMS {
        Merg::Merg(std::vector<std::uint8_t>& input_tag, std::vector<std::uint8_t>& cipher_text, std::uint64_t password)
        {
            if (input_tag.size() != 16 || cipher_text.size() != 16)
                throw std::invalid_argument("Both tag and cipher_text must be 128 bits (16 bytes)");

            this->tag = input_tag;
            this->cipehr_text = cipher_text;
            this->final_text.resize(32);
            this->password = password;
        }

        // Set password if needed
        void Merg::encryptin_final()
        {
            if (final_text.size() != 32) {
                throw std::runtime_error("Plain text must be 32 bytes (256 bits).");
            }

            std::mt19937_64 rng(password);
            std::vector<std::uint8_t> cipher(final_text);
            for (size_t i = 0; i < cipher.size(); ++i) {
                cipher[i] ^= static_cast<std::uint8_t>((rng() >> ((i % 8) * 8)) & 0xFF);
            }
            this->final_text = cipher;
        }

        void Merg::merge_tag_final()
        {
            if (this->cipehr_text.size() != 16 || this->tag.size() != 16) {
                throw std::invalid_argument("Cipher and tag must both be 128 bits (16 bytes each).");
            }

            std::vector<uint8_t> final_text(32); // 256 bits = 32 bytes
            // Copy cipher_text into the first half
            std::copy(this->cipehr_text.begin(), this->cipehr_text.end(), final_text.begin());
            // Copy tag into the second half
            std::copy(tag.begin(), tag.end(), final_text.begin() + 16);
            this->final_text = final_text;
        }

        std::vector<std::uint8_t> Merg::GetFinal()
        {
            merge_tag_final();
            encryptin_final();
            return final_text;
        }

        Merg::~Merg()
        {
            std::fill(tag.begin(), tag.end(), 0);
            std::fill(cipehr_text.begin(), cipehr_text.end(), 0);
            std::fill(final_text.begin(), final_text.end(), 0);
            password = 0;
        }

        std::vector<std::uint8_t> GetEncryption(std::vector<std::uint8_t>& plain_text, uint64_t password, int d, int m, int y)
        {
            generation gen(password, d, m, y);
            std::vector<std::uint8_t> iv = gen.GetIv();
            std::vector<std::uint8_t> key = gen.GetKey();
            Encryption encryption(key, iv);
            encryption.set_plain_text(plain_text);
            encryption.make_encryption();
            std::vector<std::uint8_t> tag = encryption.Gettag();
            std::vector<std::uint8_t> cipher_text = encryption.Getcipher_text();
            Merg merge(tag, cipher_text, password);
            std::vector<std::uint8_t> final_encryption = merge.GetFinal();
            return final_encryption;
        }
    }
}