#ifndef _PLACE_WIN_H_
#define _PLACE_WIN_H_
#include "place/place.h"

namespace i3 {
    namespace LMS {
        class place_win : public Place {
        public:
            ~place_win() override = default;
            std::string Read_secure(const std::string& regPath) override;
            void write_secure(const std::string& regPath, const std::string& data) override;
            bool exists_secure(const std::string& regPath) override;
        };
    }
}
#endif // !_PLACE_WIN_H_
