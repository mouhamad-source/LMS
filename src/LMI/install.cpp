#include "LMI/install.h"
#include "validate/validate.h"
#include "place/place_fact.h"
#include "utils/Data/Data.h"
#include "Encryption/Encryption.h"
#include "utils/TimeLMS/time_i3.h"
#include <iostream>
namespace i3 {
	namespace LMS {
		bool install(const std::string& token, const std::string& start_time, const std::uint64_t server_code )
		{
			Timecount time(start_time); 
			bool is = is_validate(token, server_code, start_time); 
			if(!is)
			{
				std::cout << "license is not valid ..." << std::endl; 
				return false;
			}
			std::bitset<128> bits = Get_key(token, server_code, start_time);
			std::bitset<128> shifted = bits >> 32;
			shifted &= std::bitset<128>(0x3FF);
			uint16_t key = static_cast<uint16_t>(shifted.to_ullong()); 
			int Kpath = static_cast<int>(key); 

			std::string path = std::to_string(Kpath); 
			PlaceFactory place;
			
			auto p = place.Create();
			
			SecureData data;
			Timecount t(start_time); 
			uint16_t count_start = t.GetCount(); 
			data.setTokenInfo(token, count_start, time.Get_current_count(), key,  server_code  );
			Encryptor enc; 
			std::string base_data  = data.getObfuscatedData();
			std::string cipher_data =  enc.encrypt(base_data); 
			p->write_secure(path, cipher_data); 
			std::cout << "Data has install in path: " + path << std::endl;
			return true; 
		}
	}
}