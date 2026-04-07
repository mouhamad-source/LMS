#include "place/place_fact.h"
#include <iostream>
using namespace i3::LMS; 
using namespace std; 
int main()
{
    PlaceFactory place;
    auto p = place.Create();
    std::string path = "118"; 

    string res = p->Read_secure(path); 
    cout << res << endl; 
}