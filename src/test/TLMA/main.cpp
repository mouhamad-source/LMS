#include <iostream>
#include "LMA/Constant_UID.h"
#include "LMA/DeviceFactory.h"
using namespace i3::LMS;
void Do()
{
	auto device = createPlatformDevice();
	device->printInfo();
}
int main(int argc, char* argv[]) {
	std::string commend = i3_LMS_commend_servercode;
	if (argc == 1)
	{
		std::cout << "not use any command..." << std::endl;
		Do();
	}
	else if (argc == 2)
	{
		if (argv[1] == commend)
		{
			Do();
		}
		else
		{
			std::cout << "Invalidate command" << std::endl;
		}
	}
	else
	{
		std::cout << "Invalidate command" << std::endl;
	}

}
