#pragma once

#include "Libraries.hpp"

struct HEXVec;
struct HEXVec_i;

namespace Hex {

// XP2 declaration 0x2cfc3e0
HEXVec Round(const HEXVec & pIn);
// XP2 declaration 0x21679b0
HEXVec * RoundArray(HEXVec * pOut, const HEXVec * pIn, unsigned int uiNum);
// XP2 declaration 0x2166be0
HEXVec_i RoundToInt(const HEXVec & pIn);

} // namespace Hex
