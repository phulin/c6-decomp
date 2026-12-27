#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitWaterProtection final : public GameEffects::Effects::UnitEffect {
    int m_iWaterResistance;
public:
    // XP2 declaration 0x235c130
    static const char * GetTypeName();
    // XP2 declaration 0x235c140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235c1a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c220
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235c240
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
