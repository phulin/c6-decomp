#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitExperienceModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23575a0
    static const char * GetTypeName();
    // XP2 declaration 0x23575b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23575c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357640
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357660
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
