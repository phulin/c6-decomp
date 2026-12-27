#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI {

struct CitySettleSiteEvaluation {
    GameCore::PlotCoord Location;
    GameCore::FixedPoint Score;
    // XP2 declaration 0x21281e0
    CitySettleSiteEvaluation();
    // XP2 declaration 0x211edb0
    AutoVariableString toString() const;
    // XP2 declaration 0x212d7f0
    bool operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const;
};

} // namespace GameCore::AI
