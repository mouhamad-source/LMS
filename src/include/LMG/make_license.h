#ifndef _MAKE_LICENSE_H_
#define _MAKE_LICENSE_H_

#include <string>

namespace MouSoun {
	namespace LMS {

		class makeLicense
		{
		private:
			std::string token;
		public:
			makeLicense(uint64_t& device_id, uint32_t License_id, uint16_t key, uint8_t policie, std::string end_date);
			std::string GetToken();
		private:
			void make(uint64_t& device_id, uint32_t License_id, uint16_t key, uint8_t policie, std::string end_date);
		};
	}
}
#endif // !MAKE_LICENSE_H