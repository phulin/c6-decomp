#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class RockBandAnalysis {
public:
    // XP2 declaration 0x202a750
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x202b410
    RockBandAnalysis();
    // XP2 declaration 0x202b440
    void Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark);
    // XP2 declaration 0x203dc10
    RockBandAnalysis(const GameCore::AI::RockBandAnalysis &);
    // XP2 declaration 0x203dce0
    RockBandAnalysis(GameCore::AI::RockBandAnalysis &&);
    // XP2 declaration 0x203ef70
    GameCore::PlotCoord Location() const;
    // XP2 declaration 0x203ef90
    GameCore::FixedPoint BaseValue() const;
    // XP2 declaration 0x203efb0
    GameCore::DistrictTypes District() const;
    // XP2 declaration 0x203eff0
    GameCore::ImprovementTypes Improvement() const;
    // XP2 declaration 0x203f020
    bool IsNationalPark() const;
    // XP2 declaration 0x203f050
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x203f0a0
    GameCore::IDType & BestUnit();
    // XP2 declaration 0x213d040
    const GameCore::IDType & BestUnit() const;
private:
    GameCore::PlayerTypes m_player;  // 0x0
    GameCore::FixedPoint m_baseValue;  // 0x4
    GameCore::DistrictTypes m_district;  // 0x8
    GameCore::ImprovementTypes m_improvement;  // 0xc
    bool m_nationalPark;  // 0x10
    GameCore::PlotCoord m_location;  // 0x14
    GameCore::IDType m_bestUnit;  // 0x1c
};

} // namespace GameCore::AI
