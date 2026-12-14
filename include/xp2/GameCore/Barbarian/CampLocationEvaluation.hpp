#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Barbarian {

class CampLocationEvaluation {
public:
    // XP2 declaration 0x2831f50
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x283cc80
    CampLocationEvaluation(GameCore::Barbarian::CampLocationEvaluation &&);
    // XP2 declaration 0x283ce40
    GameCore::Barbarian::CampLocationEvaluation & operator=(const GameCore::Barbarian::CampLocationEvaluation &);
    // XP2 declaration 0x283d590
    GameCore::Barbarian::CampLocationEvaluation & operator=(GameCore::Barbarian::CampLocationEvaluation &&);
private:
    GameCore::PlotCoord Location;  // 0x0
    GameCore::FixedPoint Score;  // 0x8
};

} // namespace xp2::GameCore::Barbarian
