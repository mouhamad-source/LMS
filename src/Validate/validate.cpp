#include "validate/validate.h"
#include "utils/TimeLMS/time_i3.h"
#include "utils/Bytes/Base64.h"
#include "LMD/Aes_decryption.h"
#include "LMD/check.h"
#include "LMD/splite.h"
#include "utils/Random/Generation.h"
#include <stdexcept>
#include <iostream>

namespace i3 {
    namespace LMS {
        bool is_validate(const std::string& token, uint64_t server_code, const std::string start_date)
        {
            std::cout << "Starting license validation..." << std::endl;

            // Time extraction
            Timecount time;
            m_time mtime = time.GetTime(start_date);
            std::cout << "Extracted Time: " << mtime.day << "/" << mtime.month << "/" << mtime.year << std::endl;

            // Decode Base64 token
            base64 b64;
            std::vector<uint8_t> cipher = b64.decoded(token);
            std::cout << "Decoded token size: " << cipher.size() << std::endl;

            // Key and IV generation
            generation gen(server_code, mtime.day, mtime.month, mtime.year);
            std::vector<uint8_t> iv = gen.GetIv();
            std::vector<uint8_t> key = gen.GetKey();
            std::cout << "Generated IV and Key." << std::endl;

            // Splitting cipher
            split s(cipher, server_code);
            std::vector<uint8_t> cipehr = s.GetCipher_text();
            std::vector<uint8_t> tag = s.GetTag();
            std::cout << "Split cipher into text and tag." << std::endl;

            // Decryption process
            decryption dec(key, iv);
            dec.Setcipher(cipehr);
            dec.SetTag(tag);
            std::vector<uint8_t> plain = dec.GetPlain();
            std::cout << "Decryption complete." << std::endl;

            // Validation check
            Check check(plain);
            std::uint16_t count = time.Get_current_count();
            std::cout << "Validation count: " << count << std::endl;

            bool is = check.is_validate(server_code, count);
            std::cout << "Final validation result: " << (is ? "Valid License" : "Invalid License") << std::endl;

            return is;
        }
        std::bitset<128> Get_key(const std::string& token, uint64_t server_code, std::string start_date)
        {

            std::cout << "Starting license validation..." << std::endl;

            // Time extraction
            Timecount time;
            m_time mtime = time.GetTime(start_date);
            std::cout << "Extracted Time: " << mtime.day << "/" << mtime.month << "/" << mtime.year << std::endl;

            // Decode Base64 token
            base64 b64;
            std::vector<uint8_t> cipher = b64.decoded(token);
            std::cout << "Decoded token size: " << cipher.size() << std::endl;

            // Key and IV generation
            generation gen(server_code, mtime.day, mtime.month, mtime.year);
            std::vector<uint8_t> iv = gen.GetIv();
            std::vector<uint8_t> key = gen.GetKey();
            std::cout << "Generated IV and Key." << std::endl;

            // Splitting cipher
            split s(cipher, server_code);
            std::vector<uint8_t> cipehr = s.GetCipher_text();
            std::vector<uint8_t> tag = s.GetTag();
            std::cout << "Split cipher into text and tag." << std::endl;

            // Decryption process
            decryption dec(key, iv);
            dec.Setcipher(cipehr);
            dec.SetTag(tag);
            std::vector<uint8_t> plain = dec.GetPlain();
            std::cout << "Decryption complete." << std::endl;

            // Validation check
            Check check; 
            std::bitset<128> bitset_data = check.Get_data(plain);
            std::cout << "for this work" << std::endl;
            //uint16_t count = extractKey(bitset_data);
            return bitset_data; 
        }
        //uint16_t extractKey(std::bitset<128> mergedBits) {
        //    return static_cast<uint16_t>((mergedBits >> 32).to_ullong() & 0x3FF);
        //}
    }

}
