#pragma once

#include "XP2/Types.hpp"

#include <string>

namespace GameEffects::LexicalConversion {

bool Convert(const std::string & from, int & to);
bool Convert(int from, std::string & to);
bool Convert(float from, std::string & to);
} // namespace GameEffects::LexicalConversion
