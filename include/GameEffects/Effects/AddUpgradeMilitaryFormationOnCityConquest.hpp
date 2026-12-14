#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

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
