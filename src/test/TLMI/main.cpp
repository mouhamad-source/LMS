#include <iostream>
#include "LMI/install.h"
using namespace i3::LMS; 
using namespace std; 
int main(int argv , char * argc[])
{
	if(argv == 1)
	{
		string token = "AZJMzLqomB3HX9syiFtbBfVNTJNE5aOj8vDDSg7ZW9I=";
		uint64_t server_code = 0x3232323232;
		string start_date = "3/5/2025";
		install(token, start_date, server_code);

	}
	 
}