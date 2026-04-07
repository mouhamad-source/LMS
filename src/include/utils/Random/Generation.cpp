#include "utils/Random/Generation.h"
#include <stdexcept>
#include <openssl/evp.h>
#include <cstring>
#include "utils/Random/Random.h"
namespace MouSoun
{
	namespace LMS
	{


        void generation::MakeIv(std::uint64_t& device_id)
        {
            iv.resize(16);
            EVP_MD_CTX* mdctx = EVP_MD_CTX_new();
            if (mdctx == nullptr) {
                throw std::runtime_error("Failed to create EVP_MD_CTX");
            }

            try {
                // Use MD5 for producing a 128-bit hash
                const EVP_MD* md = EVP_md5(); // Can be replaced with other algorithms like SHA-256, etc.

                // Initialize digest operation
                if (EVP_DigestInit_ex(mdctx, md, nullptr) != 1) {
                    throw std::runtime_error("Failed to initialize digest");
                }

                // Hash the input data
                if (EVP_DigestUpdate(mdctx, &device_id, sizeof(device_id)) != 1) {
                    throw std::runtime_error("Failed to update digest");
                }

                // Finalize the digest operation
                unsigned int hashLength = 0;
                if (EVP_DigestFinal_ex(mdctx, iv.data(), &hashLength) != 1) {
                    throw std::runtime_error("Failed to finalize digest");
                }

                // Clean up context
                EVP_MD_CTX_free(mdctx);

                // Resize hash buffer if needed
                iv.resize(hashLength);

            }
            catch (...) {
                EVP_MD_CTX_free(mdctx);
                throw;
            }

        }

        void generation::MakeKey(std::uint64_t& device_id, int d, int m, int y)
        {
            auto ran = GetRandom(d, m, y);
            ran->generate();
            std::vector<std::uint8_t> salt = ran->GetSalt();
            if (salt.size() != 16)
            {
                throw std::invalid_argument("Salt must be 128 bits (16 bytes)");
            }
            const size_t key_len = 32;
            key.resize(key_len);
            int iterations = 1000 * (d + m);
            if (iterations <= 0) {
                throw std::invalid_argument("Iteration count must be a positive number");
            }

            std::vector<uint8_t> password_buffer(sizeof(device_id));
            std::memcpy(password_buffer.data(), &device_id, sizeof(device_id));

            if (PKCS5_PBKDF2_HMAC(reinterpret_cast<const char*>(password_buffer.data()), password_buffer.size(),
                salt.data(), salt.size(),
                iterations,
                EVP_sha256(),
                key_len,
                key.data()) != 1) {
                throw std::runtime_error("PBKDF2 key derivation failed");
            }
        }

        generation::generation(std::uint64_t& device_id, int d, int m, int y)
        {
            MakeIv(device_id);
            MakeKey(device_id, d, m, y);
        }

        std::vector<std::uint8_t> generation::GetIv()
        {
            return iv;
        }
        std::vector<std::uint8_t> generation::GetKey()
        {
            return key;
        }


	}

}