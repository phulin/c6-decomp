#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::FreeCities {

class Instance {
    // XP2 declaration 0x294bbc0
    void InitializeSignals();
public:
    // XP2 declaration 0x294bc20
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    // XP2 declaration 0x294cbd0
    bool StartRetaliationBehaviorTree(GameCore::PlayerTypes target);
public:
    // XP2 declaration 0x29507b0
    ~Instance();
    // XP2 declaration 0x2cb2630
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2cb2690
    int GetIndex() const;
    // XP2 declaration 0x2cb26a0
    int GetX() const;
    // XP2 declaration 0x2cb26b0
    int GetY() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_player;  // 0x0
    int m_cityIndex;  // 0x8
    GameCore::PlotCoord m_cityLocation;  // 0xc
    bool m_living;  // 0x14
    int m_turnsSinceLastUnit;  // 0x18
    int m_iUrbanDefenses;  // 0x1c
    GameCore::PlayerTypes m_retaliationTarget;  // 0x20
    GameCore::IDType m_retaliationBehaviorTree;  // 0x24
    xp2::Type<"GameCore::UnitIndexList<bool>"> m_buildableUnits;  // 0x28
    xp2::Type<"GameCore::BuildingIndexList<bool>"> m_buildableWalls;  // 0x48
};

} // namespace xp2::GameCore::FreeCities
