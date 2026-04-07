#ifndef _AES_ENCRYPTION_H_
#define _AES_ENCRYPTION_H_
#include <vector>
namespace MouSoun {
	namespace LMS {
		class Encryption
		{
		private:
			std::vector<std::uint8_t> plain_text;//128 
			std::vector<std::uint8_t> cipher_text; // 128  
			std::vector<std::uint8_t> tag; // 128
			std::vector<std::uint8_t> key; // 256 
			std::vector<std::uint8_t> iv;
		public:
			Encryption(std::vector<std::uint8_t>& key, std::vector<std::uint8_t>& iv);
			~Encryption();
			std::vector<std::uint8_t> Getcipher_text();
			std::vector<std::uint8_t> Gettag();
			void set_plain_text(std::vector<std::uint8_t>& plain_text);
			void make_encryption();
		};
	}
}
#endif // !AES_ENCRYPTION_H