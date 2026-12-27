#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Barbarian {

struct CampLocationEvaluation {
    GameCore::PlotCoord Location;
    GameCore::FixedPoint Score;
    // XP2 declaration 0x283cd90
    CampLocationEvaluation();
    // XP2 declaration 0x2831f50
    AutoVariableString toString() const;
    // XP2 declaration 0x283d580
    bool operator<(const GameCore::Barbarian::CampLocationEvaluation & other) const;
};

} // namespace GameCore::Barbarian
