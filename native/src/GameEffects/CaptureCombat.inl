#pragma once

#include "GameEffects/ProposedCombat.hpp"

// Linux XP2 RVA 0x28e0600
inline bool GameEffects::ProposedCombat::CanCaptureCombatUnits() const {
    return bCanCaptureCombatUnits;
}
