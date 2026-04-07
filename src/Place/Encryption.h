#ifndef _ENCRYPTION_H_
#define _ENCRYPTION_H_



#include <vector>
#include <string>
#include <cstdint>
namespace i3 {
    namespace LMS {
        class Encryptor {
        public:
            Encryptor();
            ~Encryptor();

            // Encrypt the plain text and return a Base64 encoded envelope.
            std::string encrypt(const std::string& plainText);

        private:
            // AES key (32 bytes for AES-256)
            std::vector<std::uint8_t> aesKey_;
            // AES IV (16 bytes for AES-CBC)
            std::vector<std::uint8_t> aesIV_;
            // HMAC key (derived from the AES key)
            std::vector<std::uint8_t> hmacKey_;

            // Initialize internal keys if not yet set.
            void initAESKey();
            void initAESIV();
            void initHMACKey();

            // Helper functions for packing integers in big-endian order.
            void packUint16(std::vector<std::uint8_t>& buffer, std::uint16_t value) const;
            void packUint32(std::vector<std::uint8_t>& buffer, std::uint32_t value) const;

            // Build the envelope and Base64 encode it.
            std::string packAndEncode(const std::vector<std::uint8_t>& iv,
                const std::vector<std::uint8_t>& cipherText,
                const std::vector<std::uint8_t>& hmacSig) const;

            // Base64 encode binary data.
            std::string base64Encode(const std::vector<std::uint8_t>& data) const;
        };
    }
}
#endif // !_ENCRYPTION_H_