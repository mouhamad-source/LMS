#ifndef AES_DECRYPTION_H
#define AES_DECRYPTION_H
#include <vector>
namespace i3 {
	namespace LMS {
		class decryption
		{
		private:
			std::vector<std::uint8_t> cipehr_text; // 128 
			std::vector<std::uint8_t> tag; // 128 
			std::vector<std::uint8_t> key; //256 
			std::vector<std::uint8_t> iv; // 128 
			std::vector<std::uint8_t> plain_text; // 128 
		public:
			decryption(std::vector<std::uint8_t> key, std::vector<std::uint8_t> iv);
			void SetTag(std::vector<std::uint8_t> tag);
			void Setcipher(std::vector<std::uint8_t> cipher);
			std::vector<std::uint8_t> GetPlain();
			~decryption();
		private:
			void make_decryption();

		};
	}
}

#endif // !AES_DECRYPTION_H