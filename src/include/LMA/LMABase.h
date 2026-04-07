
// author: Mouhamad Hammoud.
// date: Thu April/17/2025
// Name: src/include/UID/DeviceID.h
// Purpose:
// This header file defines the Device class in the i3::LMS namespace.
// It supports platform-independent export/import for DLL usage,
// and provides an abstract base class for device management systems.
#ifndef _LMABASE_H_
#define _LMABASE_H_

#include "i3base.h"


#ifndef LMA_DLL 
#define LMAAPI DLL_EXPORT
#else
#define LMAAPI DLL_IMPORT
#endif // LMA_DLL 


#endif 