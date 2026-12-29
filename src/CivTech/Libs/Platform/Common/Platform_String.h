#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include <cstring>

namespace Platform {

namespace Details {
template<class T> std::size_t impl_strlen(const T*);
}

int strcmp(const char* left, const char* right);
int sprintf(char* destination, const char* format, ...);
int vscprintf_dargs(const char* format, ...);
int snprintf(char* destination, std::size_t size, const char* format, ...);
int strcpy_s(char* destination, std::size_t size, const char* source);
char* strncpy(char* destination, const char* source, std::size_t count);
char* strncat(char* destination, const char* source, std::size_t count);
int _strnicmp(const char* left, const char* right, std::size_t count);

enum ConvertStringResult { ConvertString_OK = 0, ConvertString_CalcLength = 1, ConvertString_Partial = 2, ConvertString_InvalidChar = 3, ConvertString_InvalidArg = 4, ConvertString_UnknownError = 5, };

} // namespace Platform

#ifdef _MSC_VER
namespace Platform {

inline int strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

inline int strcpy_s(char* dest, std::size_t size, const char* source) { return ::strcpy_s(dest, size, source); }

inline int _stricmp(const char* a, const char* b) { return ::_stricmp(a, b); }

} // namespace Platform
#endif

namespace Platform {

inline std::size_t strlen(const char* text) { return std::strlen(text); }

inline std::size_t strlen(const char16_t* text) { return Details::impl_strlen(text); }

} // namespace Platform
