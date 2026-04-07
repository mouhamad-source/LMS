#include <iostream>
#include "LMG/make_license.h"
#include "LMG/constants_lmg.h"
#include "Tdata.h"
using namespace i3::LMS;
using namespace std;
int main(int argv, char* argc[])
{
	Data* d;

	if (argv == 1)
	{
		d = fill();
		uint64_t server_code = 0x3232323232; 
		cout << server_code << endl; 
		makeLicense make(server_code, d->license_id, d->key, d->policie, d->end_date);
		string token = make.GetToken();
		cout << "your license is: " << token << endl;
		delete(d);
	}
}