#ifndef _TDATA_H_
#define _TDATA_H_
#include <string>
using namespace  std; 
typedef struct 
{
	uint64_t server_code; 
	uint32_t license_id; 
	string  end_date;
	uint16_t key : 10; 
	uint8_t policie; 
}Data;
uint64_t hashString64(const std::string& input); 
Data* fill(); 
#endif // !_TDATA_H_
