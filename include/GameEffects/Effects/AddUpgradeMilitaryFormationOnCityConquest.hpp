#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AddUpgradeMilitaryFormationOnCityConquest : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AddUpgradeMilitaryFormationOnCityConquest(Simulation::Modifiers::WorldBindings&);
    ~AddUpgradeMilitaryFormationOnCityConquest() override;
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
};

} // namespace GameEffects::Effects
