#pragma once

#include "GameEffects/Effects/CityEffect.hpp"

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Game { struct DiplomaticRelations; }

namespace Simulation::Diplomacy {
Initialization::Initializer* ActiveGame();
GameCore::Game::DiplomaticRelations* Relations(Initialization::Initializer&);
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24366a0
struct AllianceEffect : BaseEffect {
    AllianceEffect();
    bool Apply(const ModifierObjectReference&, int) override;
    virtual bool Apply(PlayerReference, PlayerReference) = 0;
    bool Remove(const ModifierObjectReference&, int) override;
    virtual bool Remove(PlayerReference, PlayerReference) = 0;
};

} // namespace GameEffects::Effects
