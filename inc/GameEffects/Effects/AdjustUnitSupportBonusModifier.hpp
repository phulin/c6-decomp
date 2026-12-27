#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitSupportBonusModifier final : public GameEffects::Effects::UnitEffect {
    int m_Percent;
public:
    // XP2 declaration 0x235b850
    static const char * GetTypeName();
    // XP2 declaration 0x235b860
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b870
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b8f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b910
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
