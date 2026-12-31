#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include <cctype>
#include <cstdarg>
#include <cstdio>

const char* Platform::strstr(const char* text, const char* pattern) { return std::strstr(text, pattern); }

// Linux Civ6 VA 0x3c43867
int Platform::sprintf(char* destination, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = std::vsprintf(destination, format, args);
    va_end(args);
    return length;
}

#ifndef _WIN32
// Linux Civ6 VA 0x2d754f7
extern "C" int _strnicmp(const char*, const char*, int);
#endif

// Linux Civ6 VA 0x3c437c7
int Platform::_strnicmp(const char* left, const char* right, std::size_t count) {
    return ::_strnicmp(left, right, static_cast<int>(count));
}

#ifdef _MSC_VER
#include <cstring>
#include <cstdlib>
#include <cwchar>

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t*, int, char*, int, const char*, int*);

namespace Platform {

int strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

int strcpy_s(char* dest, std::size_t size, const char* source) { return ::strcpy_s(dest, size, source); }

char* strcpy(char* dest, const char* source) { return std::strcpy(dest, source); }

int _stricmp(const char* a, const char* b) { return ::_stricmp(a, b); }

int stricmp(const char* a, const char* b) { return ::_stricmp(a, b); }

int strnicmp(const char* a, const char* b, std::size_t n) { return ::_strnicmp(a, b, n); }
char* strncat(char* dest, const char* source, std::size_t n) { return std::strncat(dest, source, n); }
int strncmp(const char* a, const char* b, std::size_t n) { return std::strncmp(a, b, n); }
char* strncpy(char* dest, const char* source, std::size_t n) { return std::strncpy(dest, source, n); }
int strncpy_s(char* dest, std::size_t size, const char* source, std::size_t n) {
    return ::strncpy_s(dest, size, source, n);
}
double strtod(const char* text, char** end) { return std::strtod(text, end); }
long strtol(const char* text, char** end, int base) { return std::strtol(text, end, base); }

std::size_t wchar_to_multibyte(char* dest, const wchar_t* source, std::size_t size) {
    constexpr unsigned utf8Page = 65001;
    return WideCharToMultiByte(utf8Page, 0, source, -1, dest, static_cast<int>(size), nullptr, nullptr);
}

int wcscmp(const wchar_t* a, const wchar_t* b) { return std::wcscmp(a, b); }
int _wcsicmp(const wchar_t* a, const wchar_t* b) { return ::_wcsicmp(a, b); }
int wcscpy_s(wchar_t* dest, std::size_t size, const wchar_t* source) {
    return ::wcscpy_s(dest, size, source);
}

int vscprintf(const char* format, std::va_list args) {
    return ::_vscprintf(format, args);
}

int vscprintf_dargs(const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = Platform::vscprintf(format, args);
    va_end(args);
    return length;
}

int vsnprintf(char* dest, std::size_t size, const char* format, std::va_list args) {
    if (!size) return -1;
    const int length = std::vsnprintf(dest, size, format, args);
    return length < 0 || length >= static_cast<int>(size) ? -1 : length;
}

int snprintf(char* dest, std::size_t size, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int length = Platform::vsnprintf(dest, size, format, args);
    va_end(args);
    return length;
}

namespace UTF {

// The original converter also handles the historical five- and six-byte forms.
char32_t offsetsFromFUTF8[] = {0, 0x3080, 0xe2080, 0x3c82080, 0xfa082080, 0x82082080};
unsigned char firstByteMark[] = {0, 0, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc};
char bytesFromFUTF8[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5,
};

inline unsigned short EncodedLength(char32_t& ch) {
    unsigned short bytes;
    if (ch < 0x80) bytes = 1;
    else if (ch < 0x800) bytes = 2;
    else if (ch < 0x10000) bytes = 3;
    else if (ch < 0x200000) bytes = 4;
    else if (ch < 0x4000000) bytes = 5;
    else if (ch <= 0x7fffffff) bytes = 6;
    else {
        bytes = 2;
        ch = 0xfffd;
    }
    return bytes;
}

template<class T>
unsigned GetConvertToUTF8Size(const T* source, unsigned count) {
    unsigned size = 0;
    if (source) {
        const T* end = source + count;
        while (source < end) {
            char32_t ch = *source++;
            if (ch >= 0xd800 && ch <= 0xdbff && source < end) {
                const char32_t next = *source;
                if (next >= 0xdc00 && next <= 0xdfff) {
                    ch = ((ch - 0xd800) << 10) + (next - 0xdc00) + 0x10000;
                    ++source;
                }
            }
            size += EncodedLength(ch);
        }
    }
    return size;
}

template<class T>
ConvertStringResult ConvertToUTF8(const T** input, const T* end,
                                  unsigned char** output, const unsigned char* limit) {
    const T* source = *input;
    auto* dest = *output;
    ConvertStringResult result = ConvertString_OK;
    while (source < end) {
        char32_t ch = *source++;
        if (ch >= 0xd800 && ch <= 0xdbff && source < end) {
            const char32_t next = *source;
            if (next >= 0xdc00 && next <= 0xdfff) {
                ch = ((ch - 0xd800) << 10) + (next - 0xdc00) + 0x10000;
                ++source;
            }
        }

        const unsigned short bytes = EncodedLength(ch);
        dest += bytes;
        if (dest > limit) {
            dest -= bytes;
            result = ConvertString_Partial;
            break;
        }
        // Fill continuation bytes from the end, then write the leading byte.
        switch (bytes) {
        case 6: *--dest = (ch & 0x3f) | 0x80; ch >>= 6;
        case 5: *--dest = (ch & 0x3f) | 0x80; ch >>= 6;
        case 4: *--dest = (ch & 0x3f) | 0x80; ch >>= 6;
        case 3: *--dest = (ch & 0x3f) | 0x80; ch >>= 6;
        case 2: *--dest = (ch & 0x3f) | 0x80; ch >>= 6;
        case 1: *--dest = static_cast<unsigned char>(ch | firstByteMark[bytes]);
        }
        dest += bytes;
    }
    *input = source;
    *output = dest;
    return result;
}

template<class T>
ConvertStringResult ConvertFromUTF8(const unsigned char** input, const unsigned char* end,
                                    T** output, const T* limit) {
    const auto* source = *input;
    auto* dest = *output;
    ConvertStringResult result = ConvertString_OK;
    while (source < end) {
        char32_t ch = 0;
        const unsigned short extra = bytesFromFUTF8[*source];
        // The input has a readable terminator at end. XP2 allows the last
        // continuation byte to land on that terminator.
        if (source + extra > end) {
            result = ConvertString_InvalidChar;
            break;
        }
        // Each step contributes six bits. Subtract the byte prefixes once.
        switch (extra) {
        case 5: ch += *source++; ch <<= 6;
        case 4: ch += *source++; ch <<= 6;
        case 3: ch += *source++; ch <<= 6;
        case 2: ch += *source++; ch <<= 6;
        case 1: ch += *source++; ch <<= 6;
        case 0: ch += *source++;
        }
        ch -= offsetsFromFUTF8[extra];
        if (dest >= limit) {
            result = ConvertString_Partial;
            break;
        }
        if (ch <= 0xffff) {
            *dest++ = static_cast<T>(ch);
        } else if (ch > 0x10ffff) {
            *dest++ = 0xfffd;
        } else {
            if (dest + 1 >= limit) {
                result = ConvertString_Partial;
                break;
            }
            ch -= 0x10000;
            *dest++ = static_cast<T>((ch >> 10) + 0xd800);
            *dest++ = static_cast<T>((ch & 0x3ff) + 0xdc00);
        }
    }
    *input = source;
    *output = dest;
    return result;
}

} // namespace UTF

template<class Dest, class Source>
ConvertStringResult ConvertString_VS2010(Dest*, std::size_t, const Source*, std::size_t, std::size_t*);

template<>
ConvertStringResult ConvertString_VS2010(char* dest, std::size_t capacity, const char16_t* source,
                                         std::size_t count, std::size_t* length) {
    if (!dest) {
        *length = UTF::GetConvertToUTF8Size(source, static_cast<unsigned>(count));
        return ConvertString_CalcLength;
    }
    auto* out = reinterpret_cast<unsigned char*>(dest);
    const auto result = UTF::ConvertToUTF8(&source, source + count, &out, out + (capacity - 1));
    *out = 0;
    *length = reinterpret_cast<char*>(out) - dest;
    return result;
}

template<>
ConvertStringResult ConvertString_VS2010(char16_t* dest, std::size_t capacity, const char* source,
                                         std::size_t count, std::size_t* length) {
    const auto* in = reinterpret_cast<const unsigned char*>(source);
    if (!dest) {
        // XP2 counts code points here, even when a surrogate pair will
        // occupy two code units in the destination.
        const auto* end = in + count;
        unsigned size = 0;
        ConvertStringResult result = ConvertString_CalcLength;
        while (in < end) {
            unsigned extra = UTF::bytesFromFUTF8[*in];
            if (in + extra > end) {
                result = ConvertString_InvalidChar;
                break;
            }
            in += extra + 1;
            ++size;
        }
        *length = size;
        return result;
    }
    auto* out = dest;
    const auto result = UTF::ConvertFromUTF8(&in, in + count, &out, dest + (capacity - 1));
    *out = 0;
    *length = out - dest;
    return result;
}

// The wide overloads share the UTF-16 conversion on Windows.
template<>
ConvertStringResult ConvertString_VS2010(char* dest, std::size_t capacity, const wchar_t* source,
                                         std::size_t count, std::size_t* length) {
    return ConvertString_VS2010(dest, capacity, reinterpret_cast<const char16_t*>(source), count, length);
}

template<>
ConvertStringResult ConvertString_VS2010(wchar_t* dest, std::size_t capacity, const char* source,
                                         std::size_t count, std::size_t* length) {
    return ConvertString_VS2010(reinterpret_cast<char16_t*>(dest), capacity, source, count, length);
}

template<class Dest, class Source>
ConvertStringResult ConvertString(Dest* dest, std::size_t capacity, const Source* source,
                                  std::size_t count, std::size_t* length) {
    if (!source || !length) {
        if (length) *length = 0;
        if (dest && capacity) *dest = 0;
        return ConvertString_InvalidArg;
    }
    if (!capacity && dest) {
        *length = 0;
        return ConvertString_Partial;
    }
    return ConvertString_VS2010(dest, capacity, source, count, length);
}

template ConvertStringResult ConvertString(char*, std::size_t, const char16_t*, std::size_t, std::size_t*);
template ConvertStringResult ConvertString(char16_t*, std::size_t, const char*, std::size_t, std::size_t*);
template ConvertStringResult ConvertString(char*, std::size_t, const wchar_t*, std::size_t, std::size_t*);
template ConvertStringResult ConvertString(wchar_t*, std::size_t, const char*, std::size_t, std::size_t*);

} // namespace Platform

// The Windows EASTL formatting hook delegates to Platform at XP2 0x9949a0.
namespace EA::StdC {
int Vsnprintf(char* __restrict dest, std::size_t size,
              const char* __restrict format, std::va_list args) {
    return Platform::vsnprintf(dest, size, format, args);
}
} // namespace EA::StdC
#endif
