#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitIgnoreZoc final : public GameEffects::Effects::UnitEffect {
    int m_Ignore;
public:
    // XP2 declaration 0x2359240
    static const char * GetTypeName();
    // XP2 declaration 0x2359250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359260
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23592d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23592f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
