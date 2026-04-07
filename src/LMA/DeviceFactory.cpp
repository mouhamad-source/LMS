#include  "LMA/DeviceFactory.h"

namespace MouSoun {
    namespace LMS {
        
        std::unique_ptr<Device> createPlatformDevice() {
#if defined(_WIN32) || defined(_WIN64)
            return std::make_unique<DeviceWin>();
#elif defined(__linux__)
            return std::make_unique<DeviceLinux>();
#else
            return nullptr;
#endif
        }
    }

}
