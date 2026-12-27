#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitBuildCharges final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameCore::UnitTypes m_UnitTypeIndex;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x2355890
    static const char * GetTypeName();
    // XP2 declaration 0x23558a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355690
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23557d0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x2355830
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x23558b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355900
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
