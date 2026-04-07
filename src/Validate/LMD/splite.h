#ifndef SPLITE_H
#define SPLITE_H
#include <vector>


namespace i3 {
	namespace LMS {
		class split
		{
		private:
			std::vector<std::uint8_t> tag;// 128 
			std::vector<std::uint8_t> cipher_text;//128 
			std::vector<std::uint8_t> plain_text; //256 
			std::uint64_t password;
		public:
			split(std::vector<std::uint8_t>& plain_text, std::uint64_t password);
			std::vector<std::uint8_t> GetTag();
			std::vector<std::uint8_t> GetCipher_text();
		private:
			void  decryption();
			void spilt();
		};
	}
}
#endif // !SPLITE_H