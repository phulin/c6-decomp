#pragma once

#include "XP2/Types.hpp"

#include <string>

namespace GameEffects::LexicalConversion {

bool Convert(const std::string & from, int & to);
// XP2 declaration 0x233d430
bool Convert(int from, std::string & to);
// XP2 declaration 0x233d4d0
bool Convert(float from, std::string & to);
} // namespace GameEffects::LexicalConversion
