
#ifndef _i3_BASE_H_
#define _i3_BASE_H_


#if defined(_WIN32) // __MSW__
#define DLL_IMPORT __declspec(dllimport)
#define DLL_EXPORT __declspec(dllexport)
#elif defined(__UNIX__) ||  defined(__OSX__) // For Unix-like systems (Linux/macOS)
#define DLL_IMPORT
#define DLL_EXPORT __attribute__((visibility("default")))
#else
#define DLL_IMPORT
#define DLL_EXPORT
#endif 




#endif // _i3_BASE_H
