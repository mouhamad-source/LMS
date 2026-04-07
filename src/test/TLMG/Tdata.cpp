#include "Tdata.h"
#include "LMG/constants_lmg.h"
using namespace i3::LMS; 
uint64_t hashString64(const std::string& input) {
    const uint64_t FNV_OFFSET_BASIS = 0xcbf29ce484222325;
    const uint64_t FNV_PRIME = 0x100000001b3;

    uint64_t hash = FNV_OFFSET_BASIS;

    for (char c : input) {
        hash ^= static_cast<uint64_t>(c);
        hash *= FNV_PRIME;
    }

    return hash;
}
Data* fill()
{
    Data* d = new Data; 
    uint64_t server = hashString64(Dserver_code); 
    d->server_code = server; 
    d->end_date = Dend_date; 
    d->key = static_cast<uint16_t>(Dkey); 
    d->license_id = static_cast<uint32_t>(DLicense_id); 
    d->policie = static_cast<uint8_t>(Dpolicie);
    return d; 
}