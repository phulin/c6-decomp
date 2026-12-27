#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameEffects/GovernorReference.hpp"

namespace GameEffects::Effects {

class AdjustIgnoreIdentityPressure final : public GameEffects::Effects::GovernorEffect {
    bool m_bIgnoreIdentityPressure;
public:
    // XP2 declaration 0x23d1af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1b10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1b70
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23d1ba0
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
