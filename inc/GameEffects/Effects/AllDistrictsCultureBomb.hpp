#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AllDistrictsCultureBomb final : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d8ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8ae0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d8b00
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d8b80
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
