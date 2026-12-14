#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ProposedCombat {
public:
    // XP2 declaration 0x242ffd0
    ~ProposedCombat();
private:
    const GameCore::Unit::Instance * AttackingUnit;  // 0x0
    const GameCore::District::Instance * AttackingDistrict;  // 0x8
    const GameCore::Unit::Instance * DefendingUnit;  // 0x10
    const GameCore::District::Instance * DefendingDistrict;  // 0x18
    const GameCore::Map::Plot::Instance * Plot;  // 0x20
    xp2::Type<"const GameCore::CombatTypes"> CombatType;  // 0x28
    int AttackerStrengthModifier;  // 0x2c
    int DefenderStrengthModifier;  // 0x30
    bool bCanCaptureCombatUnits;  // 0x34
    GameCore::UnitTypes eCaptureUnitType;  // 0x38
    xp2::Type<"GameEffects::ProposedCombat::PostCombatYieldList"> AttackerPostCombatYields;  // 0x40
    xp2::Type<"GameEffects::ProposedCombat::PostCombatYieldList"> DefenderPostCombatYields;  // 0x60
};

} // namespace xp2::GameEffects
