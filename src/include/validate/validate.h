#ifndef _VALIDATE_H_
#define _VALIDATE_H_
#include <string>
#include <bitset>

namespace i3 {
	namespace LMS {

		bool is_validate(const std::string& token, uint64_t server_code, const std::string start_date);
		std::bitset<128> Get_key(const std::string& token, uint64_t server_code, std::string start_date); 
		//uint16_t extractKey(std::bitset<128> mergedBits); 
	}
}
#endif // !