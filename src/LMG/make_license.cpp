
#include "LMG/make_license.h"

#include "LME/make_encryption.h"
#include "LME/License.h"
#include "utils/Bytes/Base64.h"
#include "utils/TimeLMS/time_i3.h"

namespace MouSoun {
	namespace LMS {

		makeLicense::makeLicense(std::uint64_t& device_id, std::uint32_t License_id, std::uint16_t key, std::uint8_t policie, std::string end_date)
		{
			make(device_id, License_id, key, policie, end_date);
		}
		void makeLicense::make(std::uint64_t& device_id, std::uint32_t License_id, std::uint16_t key, std::uint8_t policie, std::string end_date)
		{
			License l(device_id, License_id, policie, end_date, key);
			std::vector<std::uint8_t> token_bytes = l.GetToken();
			Timecount t;
			m_time m = t.GetCurrentTime();
			std::vector<std::uint8_t> token_encryption = GetEncryption(token_bytes, device_id, m.day, m.month, m.year);
			base64 b64;
			std::string token_encoded = b64.encoded(token_encryption);
			this->token = token_encoded;
		}
		std::string makeLicense::GetToken()
		{
			return token;
		}
	}
}