#pragma once

#include <cstdint>

using uint = unsigned int;
using uchar = unsigned char;
using BOOL = int;
#ifdef _WIN32
using DWORD = unsigned long;
using LONG = long;
#else
using DWORD = std::uint32_t;
using LONG = std::int32_t;
#endif
using HANDLE = void*;
using LPVOID = void*;
using byte = unsigned char;
using word = unsigned short;
using dword = unsigned int;
using int16 = short;
using int32 = int;
using int64 = std::int64_t;
using uint8 = unsigned char;
using uint16 = unsigned short;
using uint32 = unsigned int;
using wchar = wchar_t;
using char16 = char16_t;
using uint64 = std::uint64_t;
