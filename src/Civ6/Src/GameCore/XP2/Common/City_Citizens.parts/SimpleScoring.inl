#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.parts/SimpleScoring.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28710a0
inline SimpleScoring::SimpleScoring()
    : Plot(nullptr), NumFood(0), NumDesiredYields(0), NumOtherYields(0) {}

} // namespace GameCore::City
