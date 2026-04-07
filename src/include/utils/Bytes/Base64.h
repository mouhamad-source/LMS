#ifndef _BASE64_H_
#define _BASE64_H_

namespace MouSoun {
    namespace LMS {
#include <vector>
#include <string>
        class base64
        {
        public:
            base64()
            {
                set_base64_chars();
            }
            std::vector<uint8_t> decoded(const std::string str_data)
            {
                std::vector<uint8_t> output;
                size_t i = 0;
                uint8_t arr[4];
                uint8_t temp_arr[3];

                for (const auto& ch : str_data) {
                    if (ch == '=') break;
                    auto pos = base64_chars.find(ch);
                    if (pos == std::string::npos) continue;

                    arr[i++] = static_cast<uint8_t>(pos);
                    if (i == 4) {
                        temp_arr[0] = (arr[0] << 2) + ((arr[1] & 0x30) >> 4);
                        temp_arr[1] = ((arr[1] & 0x0f) << 4) + ((arr[2] & 0x3c) >> 2);
                        temp_arr[2] = ((arr[2] & 0x03) << 6) + arr[3];
                        for (size_t j = 0; j < 3; ++j) output.push_back(temp_arr[j]);
                        i = 0;
                    }
                }

                if (i) {
                    for (size_t k = i; k < 4; ++k) arr[k] = '\0';
                    temp_arr[0] = (arr[0] << 2) + ((arr[1] & 0x30) >> 4);
                    temp_arr[1] = ((arr[1] & 0x0f) << 4) + ((arr[2] & 0x3c) >> 2);
                    for (size_t j = 0; j < i - 1; ++j) output.push_back(temp_arr[j]);
                }

                return output;
            }
            std::string encoded(std::vector<uint8_t>& bytes)
            {
                std::string output;
                size_t i = 0;
                uint8_t arr[3];

                for (size_t j = 0; j < bytes.size(); ++j) {
                    arr[i++] = bytes[j];
                    if (i == 3) {
                        output += base64_chars[(arr[0] & 0xfc) >> 2];
                        output += base64_chars[((arr[0] & 0x03) << 4) + ((arr[1] & 0xf0) >> 4)];
                        output += base64_chars[((arr[1] & 0x0f) << 2) + ((arr[2] & 0xc0) >> 6)];
                        output += base64_chars[arr[2] & 0x3f];
                        i = 0;
                    }
                }

                if (i) {
                    for (size_t k = i; k < 3; ++k) arr[k] = '\0';
                    output += base64_chars[(arr[0] & 0xfc) >> 2];
                    output += base64_chars[((arr[0] & 0x03) << 4) + ((arr[1] & 0xf0) >> 4)];
                    if (i == 2)
                        output += base64_chars[((arr[1] & 0x0f) << 2)];
                    else
                        output += '=';
                    output += '=';
                }

                return output;
            }
        private:
            void set_base64_chars()
            {
                this->base64_chars =
                    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                    "abcdefghijklmnopqrstuvwxyz"
                    "0123456789+/";
            }
            std::string base64_chars;
        };
    }
}
#endif // !BASE64