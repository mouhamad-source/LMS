#ifndef _DEVICEID_H_
#define _DEVICEID_H_



#include "LMA/LMABase.h"
#include <string>
#include <cstdint>

namespace MouSoun {
    namespace LMS {

        class LMAAPI Device {
        protected:
            std::string serialNumber_;
            std::uint64_t hashedSerialNumber_ = 0;

        public:
            Device() = default;
            virtual ~Device() = default;

            // Accessors
            std::string getSerial() const;
            std::uint64_t getHashedSerial() const;

            // Interface for subclasses to implement how the serial number is retrieved
            virtual void fetchSerialNumber() = 0;

            // Utility
            void printInfo() const;

        protected:
            void computeHash();
        };
    }//namespace LMS
} // namespace i3
#endif // !DEVICEID_H
