#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

// Linux XP2 RVA 0x28e0600
inline bool GameEffects::ProposedCombat::CanCaptureCombatUnits() const {
    return bCanCaptureCombatUnits;
}
