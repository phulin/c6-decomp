#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitParadropAbility final : public GameEffects::Effects::UnitEffect {
    bool m_CanParadrop;
public:
    // XP2 declaration 0x23a95f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9670
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a9690
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
