#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class CitySettleSiteEvaluation {
public:
    // XP2 declaration 0x211edb0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CitySettleSiteEvaluation();
    CitySettleSiteEvaluation(GameCore::AI::CitySettleSiteEvaluation &&);
    GameCore::AI::CitySettleSiteEvaluation & operator=(const GameCore::AI::CitySettleSiteEvaluation &);
    bool operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const;
    GameCore::AI::CitySettleSiteEvaluation & operator=(GameCore::AI::CitySettleSiteEvaluation &&);
    CitySettleSiteEvaluation(const GameCore::AI::CitySettleSiteEvaluation &);
private:
    friend class GrandStrategic;
    friend class CityPlanner;
    friend struct GrandStrategicTest;
    GameCore::PlotCoord Location;  // 0x0
    GameCore::FixedPoint Score;  // 0x8
};

} // namespace GameCore::AI
