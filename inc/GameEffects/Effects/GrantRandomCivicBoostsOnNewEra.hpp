#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantRandomCivicBoostsOnNewEra final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    bool m_ApplyImmediately;
public:
    // XP2 declaration 0x236cb10
    static const char * GetTypeName();
    // XP2 declaration 0x236cb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236cb30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236cbe0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236cc00
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
