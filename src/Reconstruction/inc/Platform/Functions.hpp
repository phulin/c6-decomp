#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform {

// XP2 declaration 0x2824c30
void AssertEnable(bool bEnable);
// XP2 declaration 0x2d023c0
void dprintf(const char * format, ...);

} // namespace Platform

inline void Platform::AssertEnable(bool) {}
