#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class CityReligionAnalysis {
public:
    // XP2 declaration 0x2172040
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x217a2b0
    CityReligionAnalysis();
    // XP2 declaration 0x217a410
    ~CityReligionAnalysis();
    // XP2 declaration 0x217ae50
    CityReligionAnalysis(const GameCore::AI::CityReligionAnalysis &);
    // XP2 declaration 0x217af50
    CityReligionAnalysis(GameCore::AI::CityReligionAnalysis &&);
private:
    xp2::Type<"GameCore::Player::CityID"> CityId;  // 0x0
    GameCore::PlotCoord Location;  // 0x8
    GameCore::PlotCoord ReachableLocation;  // 0x10
    GameCore::FixedPoint ConversionScore;  // 0x18
    GameCore::FixedPoint StrengthNeededForMajority;  // 0x1c
    bool AlreadyConverted;  // 0x20
    GameCore::FixedPoint CommittedConversionScore;  // 0x24
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> AssignedUnits;  // 0x28
};

} // namespace GameCore::AI
