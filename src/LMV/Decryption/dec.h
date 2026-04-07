#ifndef _DEC_H_
#define _DEC_H_

#include <vector>
#include <string>
#include <cstdint>


namespace i3 {
    namespace LMS {
        class Decryptor {
        public:
            Decryptor();
            ~Decryptor();

            // Decrypt the Base64 envelope and return the plain text.
            std::string decrypt(const std::string& mergedData);

        private:
            std::vector<std::uint8_t> aesKey_;
            std::vector<std::uint8_t> aesIV_;
            std::vector<std::uint8_t> hmacKey_;

            void initAESKey();
            void initAESIV();
            void initHMACKey();

            // Base64 decode helper.
            std::vector<std::uint8_t> base64Decode(const std::string& encodedData) const;

            // Unpack integers (big-endian)
            std::uint16_t unpackUint16(const std::vector<std::uint8_t>& buffer, size_t offset) const;
            std::uint32_t unpackUint32(const std::vector<std::uint8_t>& buffer, size_t offset) const;

            // Decode and unpack the envelope.
            void decodeAndUnpack(const std::string& encodedBlob,
                std::vector<std::uint8_t>& outIv,
                std::vector<std::uint8_t>& outCipherText,
                std::vector<std::uint8_t>& outHMAC) const;
        };
    }
}
#endif // !_DEC_H_