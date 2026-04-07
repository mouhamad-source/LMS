#ifndef _DATA_H_
#define _DATA_H_
#include <string>
#include <cstdint>
#include <vector>
#include <iostream>
namespace i3 {
    namespace LMS {
        struct Token {
            std::string licenseToken;
            std::uint16_t startTime;
            int identifier;
            std::uint64_t serverIdentifier;
            std::uint16_t expirationTime;
        };

        class SecureData {
        public:
            SecureData() = default;
            ~SecureData() = default;

            // Set the token fields.
            void setTokenInfo(const std::string& licenseToken,
                std::uint16_t startTime,
                std::uint16_t expirationTime,
                int identifier,
                std::uint64_t serverIdentifier);

            // Returns the obfuscated (encrypted) token as a hex string.
            std::string getObfuscatedData();

            // Deobfuscates (decrypts) the given hex string and returns the Token structure.
            Token getToken(const std::string& obfuscationStr);

        private:
            // Serialize the token structure into a plain text string.
            std::string serializeToken() const;

            // Deserialize a plain text string into a Token structure.
            Token deserializeToken(const std::string& serializedToken) const;

            // Encrypt (obfuscate) the plain text data using AES-256-GCM.
            std::string performEncryption(const std::string& plainText) const;

            // Decrypt the cipher data (IV || ciphertext || tag) and return the plain text.
            std::string performDecryption(const std::vector<unsigned char>& cipherData) const;

            // Convert a byte buffer into a hex string.
            std::string bytesToHex(const unsigned char* data, size_t length) const;

            // Convert a hex string back into a byte vector.
            std::vector<unsigned char> hexToBytes(const std::string& hexStr) const;

            Token tokenData_{};
        };
    }
}
#endif // !_DATA_H_H
