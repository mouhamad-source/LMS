#ifndef _LMIBASE_H_
#define _LMIBASE_H_

#include "i3base.h"


#ifndef LMI_DLL 
#define LMIAPI DLL_EXPORT
#else
#define LMIAPI DLL_IMPORT
#endif // LMI_DLL 


#endif // !_LMIBASE_H_
