#ifndef _PLACE_FACT_H_
#define _PLACE_FACT_H
#include <memory>
#include "place/place.h"

namespace i3 {
	namespace LMS {
		class PLACEAPI PlaceFactory {
		public:
			std::unique_ptr<Place> Create();
		};
	}
}

#endif // !_PLACE_FACT_H_