#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

// XP2 declaration 0x2d023c0
void dprintf(const char * format, ...);

} // namespace Platform

// Linux XP2 RVA 0x2d023c0
inline void Platform::dprintf(const char*, ...) {}
