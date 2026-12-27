#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects {

struct GreatPersonIndividualReference {
    GameEffects::UnitReference Unit;
    GameCore::GreatPersonIndividualTypes eGreatPersonIndividual;
    // XP2 declaration 0x23de240
    GreatPersonIndividualReference();
    // XP2 declaration 0x23de250
    GreatPersonIndividualReference(GameEffects::UnitReference unit, GameCore::GreatPersonIndividualTypes greatPersonIndividual);
    // XP2 declaration 0x242f9b0
    static GameEffects::GreatPersonIndividualReference Create(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes eAbility);
    // XP2 declaration 0x23de260
    bool operator==(const GameEffects::GreatPersonIndividualReference & other) const;
    // XP2 declaration 0x23de280
    bool operator<(const GameEffects::GreatPersonIndividualReference & other) const;
};

} // namespace GameEffects
