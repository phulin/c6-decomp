#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitDisasterCharges final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23d7a40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7a60
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7a90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
