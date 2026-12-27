#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitWMDProtection final : public GameEffects::Effects::UnitEffect {
    int m_iBlastResistance;
    int m_iFalloutResistance;
public:
    // XP2 declaration 0x235bf30
    static const char * GetTypeName();
    // XP2 declaration 0x235bf40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235bfe0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c0b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235c0f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
