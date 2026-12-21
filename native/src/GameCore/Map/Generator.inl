#pragma once

#include "GameCore/Map/Generator.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb8d0
inline GameCore::Random & Generator::GetRandom() {
    return ms_kRandom;
}

} // namespace GameCore::Map
