#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameEffects/GovernorReference.hpp"

namespace GameEffects::Effects {

class AdjustChangeResourcePowerProvidedGovernor final : public GameEffects::Effects::GovernorEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23ce520
    static const char * GetTypeName();
    // XP2 declaration 0x23ce530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce540
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce5c0
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23ce5e0
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
