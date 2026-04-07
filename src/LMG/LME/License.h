#ifndef _LICENSE_H_
#define _LICENSE_H_

#include <string>
#include <vector>
#include <bitset>


namespace MouSoun {
	namespace LMS {
		class License
		{
		private:
			typedef struct
			{
				std::uint64_t server_code;
				std::uint32_t license_id;
				std::uint16_t key : 10;
				std::uint8_t policie;
				std::uint16_t end_date;
			}token;
			std::vector<std::uint8_t> Token_bits;
			token* t = new token();
		public:
			~License();
			License(std::uint64_t server_code, std::uint32_t License_id, std::uint8_t policie, std::string end_date, std::uint16_t  key);
			std::vector<std::uint8_t> GetToken();
		private:
			void fill_token(std::uint64_t server_code, std::uint32_t License_id, std::uint8_t policie, std::string end_date, std::uint16_t  key);
			std::bitset<128> merge_token();
			std::uint16_t Get_end_date(const std::string& str_date);
			std::vector<std::uint8_t> Bits_to_Byts(std::bitset<128>& input);
			void make_bits();
		};
	}
}
#endif 