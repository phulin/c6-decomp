#include "HEXVec.hpp"
#include "au/HEXVec.cpp.h"

// Linux XP2 RVA 0x21679a0
HEXVec::HEXVec() : v{0.0f, 0.0f, 0.0f, 1.0f} {}

// Linux XP2 RVA 0x2126330
HEXVec::HEXVec(float xx, float yy, float zz) : v{xx, yy, zz, 1.0f} {}
