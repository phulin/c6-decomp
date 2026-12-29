#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Platform {

// Civ6 0x3c449e3 reads a 64-bit FILETIME and optionally converts it
// to signed milliseconds since the Unix epoch.
int64 GetTime(bool unixMilliseconds, bool utc);

} // namespace Platform
