#include "LMV/valid.h"
#include "place/place_fact.h"
#include "Decryption/dec.h"
#include  "utils/Data/Data.h"
#include "validate/validate.h"
#include "utils/TimeLMS/time_i3.h"
#include "Decryption/Encryption.h"

namespace i3
{
	namespace LMS
	{
		bool valid_license(int id)
		{
			PlaceFactory place;
			auto p = place.Create(); 
			std::string path = std::to_string(id); 
			std::string cipher_data = p->Read_secure(path);
			std::cout << "cipher_data: " << cipher_data << std::endl; 
			Decryptor dec; 
			std::string plain_data = dec.decrypt(cipher_data); 
			std::cout << "plain_data: " << plain_data << std::endl;
			SecureData secure; 
			Token t = secure.getToken(plain_data); 
			std::cout << t.licenseToken << std::endl; 
			Timecount time; 
			std::uint16_t current_time = time.Get_current_count(); 
			std::string start_time = time.Get_str_count(t.startTime);
			std::cout << start_time << std::endl; 
			bool is = is_validate(t.licenseToken, t.serverIdentifier, start_time);
			if(!is)
			{
				std::cout << "the license is not valid.." << std::endl; 
				p->write_secure(path, "0"); 
			}
			if(current_time < t.expirationTime)
			{
				std::cout << "you edit in the time of the device.. " << std::endl; 
				std::cout << "this is not valid" << std::endl; 
				p->write_secure(path, "0");
			}
			std::cout << "your license is: " << std::endl; 
			std::cout << "License Token: " << t.licenseToken << "\n";
			std::cout << "Start Time: " << t.startTime << "\n";
			std::cout << "Identifier: " << t.identifier << "\n";
			std::cout << "Server Identifier: " << t.serverIdentifier << "\n";
			std::cout << "Expiration Time: " << t.expirationTime << "\n";
			SecureData data_set; 
			data_set.setTokenInfo(t.licenseToken, t.startTime, current_time, t.identifier, t.serverIdentifier); 
			std::string retoken = data_set.getObfuscatedData(); 
			Encryptor enc; 
			std::string recipher = enc.encrypt(retoken); 
			p->write_secure(path, recipher); 
			std::cout << "license is good valid" << std::endl; 
			return true; 
		}
	}
}