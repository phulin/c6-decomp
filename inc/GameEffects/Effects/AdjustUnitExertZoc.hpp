#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitExertZoc final : public GameEffects::Effects::UnitEffect {
    bool m_Exert;
public:
    // XP2 declaration 0x23573d0
    static const char * GetTypeName();
    // XP2 declaration 0x23573e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23573f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357450
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357470
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
