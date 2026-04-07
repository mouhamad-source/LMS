#ifndef _DEVICE_FACTORY_H_
#define _DEVICE_FACTORY_H_

#include <memory>
#include "LMA/DeviceID.h"

#if defined(_WIN32) || defined(_WIN64)
#include "platform/win/DeviceWin.h"
#elif defined(__linux__)
#include "platform/linux/DeviceLinux.h"
#elif defined(__APPLE__)
#include "platform/mac/DeviceMac.h"
#else
#error "Unsupported platform"
#endif

namespace MouSoun {
    namespace LMS {

        /**
         * @brief Factory function to create the appropriate Device instance
         *        for the current platform.
         *
         * @return std::unique_ptr<Device> A smart pointer to the created Device.
         */
        LMAAPI std::unique_ptr<Device> createPlatformDevice();
    }
}

#endif // DEVICE_FACTORY_H
