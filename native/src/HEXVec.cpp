#include "HEXVec.hpp"

// Linux XP2 RVA 0x21679a0
HEXVec::HEXVec() : v{0.0f, 0.0f, 0.0f, 1.0f} {}

// Linux XP2 RVA 0x2166bb0
HEXVec::HEXVec(float xx, float yy) : v{xx, yy, -xx - yy, 1.0f} {}

// Linux XP2 RVA 0x2126330
HEXVec::HEXVec(float xx, float yy, float zz) : v{xx, yy, zz, 1.0f} {}

// Linux XP2 RVA 0x2167980
HEXVec::HEXVec(const HEXVec& rhs) : v{rhs.x, rhs.y, rhs.z, 1.0f} {}
