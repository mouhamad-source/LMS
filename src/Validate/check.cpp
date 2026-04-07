#include "LMD/check.h"
#include <stdexcept>
namespace i3 {
    namespace LMS {
        Check::Check(std::vector<std::uint8_t>& input)
        {
            std::bitset<128> data = Get_data(input);
            this->data = data;
        }
        Check::~Check()
        {
        }
        bool Check::is_validate(std::uint64_t device_id, uint16_t current_date)
        {
            bool is = check_id(device_id) && check_time(current_date);
            return is;
        }
        std::bitset<128> Check::Get_data(std::vector<std::uint8_t>& input)
        {
            if (input.size() != 16)
                throw std::invalid_argument("Expected 16 bytes.");

            std::bitset<128> bits;


            for (int i = 0; i < 16; ++i) {

                int originalByteIndex = 15 - i;

                int startPos = originalByteIndex * 8;

                for (int bit = 0; bit < 8; ++bit) {

                    if (input[i] & (1 << bit)) {
                        bits.set(startPos + bit, true);
                    }
                }
            }

            return bits;
        }



        bool Check::check_id(std::uint64_t server_code)
        {
            std::bitset<64> serverBits;
            for (int i = 0; i < 64; ++i)
                serverBits[i] = data[i + 64];
            uint64_t device_id = serverBits.to_ullong();
            return (device_id == server_code);
        }

        bool Check::check_time(uint16_t current_date)
        {
            std::bitset<16> endBits;
            for (int i = 0; i < 16; ++i)
                endBits[i] = data[i + 48];
            uint16_t end_date = static_cast<std::uint16_t>(endBits.to_ulong());
            return (end_date >= current_date);
        }
    }
}