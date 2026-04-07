#include "LMA/DeviceID.h"

#include <iostream>
#include <functional>

namespace MouSoun {
    namespace LMS {

        void Device::computeHash() {
            std::hash<std::string> hasher;
            hashedSerialNumber_ = static_cast<std::uint64_t>(hasher(serialNumber_));
        }

        void Device::printInfo() const {
            std::cout << "Serial Number: " << serialNumber_ << '\n';
            std::cout << "Hashed Serial Number: 0x" << std::hex << hashedSerialNumber_ << std::dec << '\n';
        }

        std::string Device::getSerial() const {
            return serialNumber_;
        }

        std::uint64_t Device::getHashedSerial() const {
            return hashedSerialNumber_;
        }
    }
}
