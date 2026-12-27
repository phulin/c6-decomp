#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitPerLuxuryAttackModifier final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2359f70
    static const char * GetTypeName();
    // XP2 declaration 0x2359f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359f90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a010
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a030
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
