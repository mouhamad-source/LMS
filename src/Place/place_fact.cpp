#include "place/place_fact.h"
#if defined(_WIN32)
#include "platform/win/place_win.h"
        namespace i3 {
            namespace LMS {
                std::unique_ptr<Place> PlaceFactory::Create() {
                    return std::make_unique<place_win>();
                }
            }
        }
#elif defined(__APPLE__)
        // macOS
#include "platfrom/MAC/place_mac.h"
        std::unique_ptr<Place> PlaceFactory::Create() {
            return std::make_unique<place_mac>();
        }
#else
        // Assume Linux/Unix
#include "platfrom/linux/place_linux.h"
        std::unique_ptr<Place> PlaceFactory::Create() {
            return std::make_unique<place_linux>();
        }
#endif
    