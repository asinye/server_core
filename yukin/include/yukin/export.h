#ifndef YUKIN_INCLUDE_YUKIN_EXPORT_H
#define YUKIN_INCLUDE_YUKIN_EXPORT_H
/*接口设计*/
#if defined(_WIN32) && defined(YUKIN_SHARED_LIBRARY)
#if defined(YUKIN_BUILDING_LIBRARY)
#define YUKIN_API __declspec(dllexport)
#else
#define YUKIN_API __declspec(dllimport)
#endif
#elif defined(__GNUC__) && defined(YUKIN_SHARED_LIBRARY)
#define YUKIN_API __attribute__((visibility("default")))
#else
#define YUKIN_API
#endif



#endif