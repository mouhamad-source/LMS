#ifndef _INSTALL_H_
#define _INSTALL_H_
#include "LMI/LMIBase.h"
#include <string>

namespace i3 {
	namespace LMS{

		LMIAPI  bool install(const std::string& token, const std::string& start_time, const std::uint64_t server_code);
	}
}
#endif // !

