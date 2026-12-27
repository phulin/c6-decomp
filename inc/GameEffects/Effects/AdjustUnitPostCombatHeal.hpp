#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitPostCombatHeal final : public GameEffects::Effects::UnitEffect {
    int m_iHealAmount;
public:
    // XP2 declaration 0x235a130
    static const char * GetTypeName();
    // XP2 declaration 0x235a140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a150
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a1d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a1f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
