#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AddUpgradeMilitaryFormationOnCityConquest : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AddUpgradeMilitaryFormationOnCityConquest(c6::modifiers::WorldBindings&);
    ~AddUpgradeMilitaryFormationOnCityConquest() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
};

} // namespace GameEffects::Effects
