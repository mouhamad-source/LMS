#ifndef _MAKE_ENCRYPTION_H_
#define _MAKE_ENCRYPTION_H_

#include<vector>

namespace MouSoun {
	namespace LMS {
		class Merg
		{
		private:
			std::vector<std::uint8_t> tag; // 128 bits 
			std::vector<std::uint8_t> cipehr_text; // 128 bits
			std::vector<std::uint8_t> final_text; // 256 bits 
			std::uint64_t password;
		public:
			Merg(std::vector<std::uint8_t>& tag, std::vector<std::uint8_t>& cipher_text, std::uint64_t password);
			std::vector<std::uint8_t> GetFinal();
			~Merg();
		private:
			void merge_tag_final();
			void encryptin_final();
		};


		std::vector<std::uint8_t> GetEncryption(std::vector<std::uint8_t>& plain_text, uint64_t password, int d, int m, int y);
	}
}
#endif