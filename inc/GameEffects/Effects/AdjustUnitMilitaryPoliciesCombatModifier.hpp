#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitMilitaryPoliciesCombatModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23597f0
    static const char * GetTypeName();
    // XP2 declaration 0x2359800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359810
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359890
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23598b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
