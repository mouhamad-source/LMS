#ifndef DEVICEWIN_H
#define DEVICEWIN_H

#include "LMA/DeviceID.h"

namespace MouSoun {
    namespace LMS {
        class LMAAPI  DeviceWin : public Device {
        public:
            DeviceWin(); 
            ~DeviceWin() override = default;

            void fetchSerialNumber() override;

        private:
            std::string retrieveSerialFromWMI() const;
        };

    }//namespace LMS
} // namespace i3

#endif // DEVICE_WIN_H
