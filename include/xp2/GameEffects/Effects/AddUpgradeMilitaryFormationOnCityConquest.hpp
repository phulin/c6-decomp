#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddUpgradeMilitaryFormationOnCityConquest : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a14a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a14b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a14c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a14d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a14f0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x24357d0
    virtual ~AddUpgradeMilitaryFormationOnCityConquest();
    // XP2 declaration 0x2573150
    AddUpgradeMilitaryFormationOnCityConquest();
};

} // namespace xp2::GameEffects::Effects
