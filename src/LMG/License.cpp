#include "utils/TimeLMS/time_i3.h"
#include "LME/License.h"
namespace MouSoun {
	namespace LMS {
		std::bitset<128> License::merge_token()
		{
			std::bitset<128> bits;

			bits |= std::bitset<128>(t->license_id);

			bits |= (std::bitset<128>(t->key & 0x3FF) << 32);


			bits |= (std::bitset<128>(t->policie & 0x3F) << 42);

			bits |= (std::bitset<128>(t->end_date) << 48);


			bits |= (std::bitset<128>(t->server_code) << 64);

			return bits;
		}
		std::vector<std::uint8_t> License::GetToken()
		{
			make_bits();
			return Token_bits;
		}
		License::~License()
		{
			delete t;
		}
		License::License(std::uint64_t server_code, std::uint32_t License_id, std::uint8_t policie, std::string end_date, std::uint16_t  key)
		{
			fill_token(server_code, License_id, policie, end_date, key);
		}
		void License::fill_token(std::uint64_t server_code, std::uint32_t License_id, std::uint8_t policie, std::string end_date, std::uint16_t  key)
		{
			t->server_code = server_code;
			t->license_id = License_id;
			t->end_date = Get_end_date(end_date);
			t->key = key;
			t->policie = policie;
		}
		std::uint16_t License::Get_end_date(const std::string& str_date)
		{
			Timecount time(str_date);
			time.conv_str_bits_date();
			return time.GetCount();
		}

		std::vector<std::uint8_t> License::Bits_to_Byts(std::bitset<128>& input)
		{

			std::vector<uint8_t> bytes(16);
			for (int byteIndex = 0; byteIndex < 16; ++byteIndex) {
				uint8_t byte = 0;
				for (int bit = 0; bit < 8; ++bit) {
					if (input[byteIndex * 8 + bit]) {
						byte |= (1 << bit);
					}
				}
				bytes[15 - byteIndex] = byte;
			}
			return bytes;


		}

		void License::make_bits()
		{
			std::bitset<128> bits_res = merge_token();
			std::vector<std::uint8_t> bytes_res = Bits_to_Byts(bits_res);
			this->Token_bits = bytes_res;
		}
	}
}
