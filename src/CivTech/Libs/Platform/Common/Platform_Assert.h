#pragma once

namespace Platform {
inline void AssertEnable(bool) {}
} // namespace Platform


namespace Platform {

// XP2 declaration 0x2824c30
void AssertEnable(bool bEnable);

} // namespace Platform
