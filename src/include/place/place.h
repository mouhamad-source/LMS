#ifndef _PLACE_H_
#define _PLACE_H_
#include "place/placebase.h"
#include <string>
namespace i3 {
    namespace LMS {
        class PLACEAPI Place {
        public:
            virtual ~Place() = default;
            Place() = default;

            // Pure virtual functions to read and write secure data.
            virtual std::string Read_secure(const std::string& path_file) = 0;
            virtual void write_secure(const std::string& path_file, const std::string& data) = 0;

            // Example helper: Check if secure data exists.
            virtual bool exists_secure(const std::string& path_file) = 0;
        };
    }
}
#endif // !_PLACE_H_

