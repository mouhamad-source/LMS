#ifndef _GENERATION_H_
#define _GENERATION_H_
#include <vector>
namespace MouSoun
{
	namespace LMS
	{
		class generation
		{
		private:
			std::vector<std::uint8_t> iv;
			std::vector<std::uint8_t> key;
		public:
			generation(std::uint64_t& device_id, int d, int m, int y);
			std::vector<std::uint8_t> GetIv();
			std::vector<std::uint8_t> GetKey();
		private:
			void MakeIv(std::uint64_t& device_id);
			void MakeKey(std::uint64_t& device_id, int d, int m, int y);

		};
	}
}
#endif // !1
