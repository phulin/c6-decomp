#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::MoodTypes {

enum class Type : uint { UNDEFINED = static_cast<uint>(-1), ANY = 229329601, HAPPY = static_cast<uint>(-1236877690), NEUTRAL = 1688134677, UNHAPPY = static_cast<uint>(-1447609367), ENRAGED = static_cast<uint>(-1444735172), DEFEATED = static_cast<uint>(-594997270), };

} // namespace GameCore::Diplomacy::MoodTypes
