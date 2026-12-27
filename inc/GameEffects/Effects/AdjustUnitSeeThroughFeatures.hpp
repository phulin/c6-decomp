#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitSeeThroughFeatures final : public GameEffects::Effects::UnitEffect {
    int m_bCanSee;
public:
    // XP2 declaration 0x235b2e0
    static const char * GetTypeName();
    // XP2 declaration 0x235b2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b300
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b370
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b390
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
