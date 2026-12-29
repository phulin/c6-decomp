#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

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
