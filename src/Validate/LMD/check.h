#ifndef CHECK_H
#define CHECK_H
#include <vector>
#include <bitset>
namespace i3 {
	namespace LMS {
		class Check
		{
		private:
			std::bitset<128> data;
		public:
			Check(std::vector<std::uint8_t>& input);
			Check() {}; 
			~Check();
			bool is_validate(std::uint64_t device_id, uint16_t current_date);
			std::bitset<128> Get_data(std::vector<std::uint8_t>& input);
		private:
			bool check_id(std::uint64_t server_code);
			bool check_time(uint16_t current_date);

		};
	}
}
#endif // !CHECK_H