#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Types {

// The 2024 Windows build stores paths as UTF-16; Linux keeps wide characters.
#ifdef _WIN32
using IOPath = char16;
#define IOPATH(text) u##text
#else
using IOPath = wchar;
#define IOPATH(text) L##text
#endif

} // namespace Types
