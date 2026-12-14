#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects::LexicalConversion {

// XP2 declaration 0x233d410
bool Convert(const xp2::Type<"std::__1::string"> & from, int & to);
// XP2 declaration 0x233d430
bool Convert(int from, xp2::Type<"std::__1::string"> & to);
// XP2 declaration 0x233d4d0
bool Convert(float from, xp2::Type<"std::__1::string"> & to);
} // namespace xp2::GameEffects::LexicalConversion
