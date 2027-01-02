#pragma once

#include <cstddef>

#include <cstring>

namespace Platform {

namespace Details {
template<class T> std::size_t impl_strlen(const T*);
template<class T> T impl_tolower(T);
template<class T> int impl_strcmp(const T*, const T*);
template<class T> int impl_stricmp(const T*, const T*);
template<class T> T* impl_strcpy(T*, const T*);
template<class T> int impl_strcpy_s(T*, std::size_t, const T*);
template<class T> int impl_strncpy_s(T*, std::size_t, const T*, std::size_t);
template<class T> const T* impl_strrchr(const T*, T);
}

std::size_t wchar_to_multibyte(char* dest, const wchar_t* source, std::size_t size);
const char* strstr(const char* text, const char* pattern);
int strcmp(const char* left, const char* right);
int sprintf(char* destination, const char* format, ...);
int vscprintf_dargs(const char* format, ...);
int snprintf(char* destination, std::size_t size, const char* format, ...);
int strcpy_s(char* destination, std::size_t size, const char* source);
char* strncpy(char* destination, const char* source, std::size_t count);
char* strncat(char* destination, const char* source, std::size_t count);
int _stricmp(const char* left, const char* right);
int _strnicmp(const char* left, const char* right, std::size_t count);
double strtod(const char* text, char** end);
long strtol(const char* text, char** end, int base);

inline __attribute__((always_inline)) int atoi(const char* str) { return static_cast<int>(Platform::strtol(str, nullptr, 10)); }

inline __attribute__((always_inline)) float atof(const char* str) { return static_cast<float>(Platform::strtod(str, nullptr)); }

enum ConvertStringResult { ConvertString_OK = 0, ConvertString_CalcLength = 1, ConvertString_Partial = 2, ConvertString_InvalidChar = 3, ConvertString_InvalidArg = 4, ConvertString_UnknownError = 5, };

// Source is a terminated string. Count excludes the terminator and capacity
// includes it. Pass a null destination to query the converted length.
template<class Dest, class Source>
ConvertStringResult ConvertString(Dest* dest, std::size_t capacity, const Source* source,
                                  std::size_t count, std::size_t* length);

inline std::size_t strlen(const char* text) { return std::strlen(text); }

inline __attribute__((always_inline)) std::size_t strlen(const char16_t* text) { return Details::impl_strlen(text); }

int _wcsicmp(const wchar_t* left, const wchar_t* right);

inline __attribute__((always_inline)) int _stricmp(const wchar_t* left, const wchar_t* right) { return _wcsicmp(left, right); }

inline __attribute__((always_inline)) int _stricmp(const char16_t* left, const char16_t* right) { return Details::impl_stricmp(left, right); }

int wcscpy_s(wchar_t* destination, std::size_t size, const wchar_t* source);

inline __attribute__((always_inline)) int strcpy_s(wchar_t* destination, std::size_t size, const wchar_t* source) {
    return wcscpy_s(destination, size, source);
}

inline __attribute__((always_inline)) int strcpy_s(char16_t* destination, std::size_t size, const char16_t* source) {
    return Details::impl_strcpy_s(destination, size, source);
}

} // namespace Platform
