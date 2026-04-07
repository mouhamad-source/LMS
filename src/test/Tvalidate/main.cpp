#include "validate/validate.h"
#include <iostream>
using namespace i3::LMS; 
using namespace std; 
uint16_t extract_key(const std::bitset<128>& bits) {
	// Shift right by 32 bits to move the key to the lower bits
	std::bitset<128> shifted = bits >> 32;
	// Mask the lower 10 bits (0x3FF is 10 bits set)
	shifted &= std::bitset<128>(0x3FF);
	// Convert to uint16_t
	return static_cast<uint16_t>(shifted.to_ullong());
}
int main(int argv , char *argc[])
{
	if(argv == 1)
	{
		string token = "AZJMzLqomB3HX9syiFtbBfVNTJNE5aOj8vDDSg7ZW9I=";
		string token1 = "AZJMzLqomB3HX9syiFtbBfVNTJNE5aOj8vDDSg7ZW9I=";
		uint64_t server_code = 0x3232323232;
		string start_date = "3/5/2025";
		bool is = is_validate(token1, server_code, start_date); 
		cout << is << endl;
		bitset<128> data = Get_key(token1, server_code, start_date);
		//data |= (std::bitset<128>(0x2AB) << 32); 
		cout << extract_key(data) << endl;

	}
}