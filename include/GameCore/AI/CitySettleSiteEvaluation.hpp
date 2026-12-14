#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class CitySettleSiteEvaluation {
public:
    // XP2 declaration 0x211edb0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21281e0
    CitySettleSiteEvaluation();
    // XP2 declaration 0x212bfa0
    CitySettleSiteEvaluation(GameCore::AI::CitySettleSiteEvaluation &&);
    // XP2 declaration 0x212d0b0
    GameCore::AI::CitySettleSiteEvaluation & operator=(const GameCore::AI::CitySettleSiteEvaluation &);
    // XP2 declaration 0x212d7f0
    bool operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const;
    // XP2 declaration 0x212d800
    GameCore::AI::CitySettleSiteEvaluation & operator=(GameCore::AI::CitySettleSiteEvaluation &&);
    // XP2 declaration 0x2134520
    CitySettleSiteEvaluation(const GameCore::AI::CitySettleSiteEvaluation &);
private:
    friend class GrandStrategic;
    GameCore::PlotCoord Location;  // 0x0
    GameCore::FixedPoint Score;  // 0x8
};

} // namespace GameCore::AI
