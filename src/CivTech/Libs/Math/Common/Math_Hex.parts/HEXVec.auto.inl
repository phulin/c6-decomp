#pragma once
#include "CivTech/Libs/Math/Common/Math_Hex.h"
inline HEXVec::HEXVec() : v{0.0f, 0.0f, 0.0f, 1.0f} {}
inline HEXVec::HEXVec(float xx, float yy, float zz) : v{xx, yy, zz, 1.0f} {}
