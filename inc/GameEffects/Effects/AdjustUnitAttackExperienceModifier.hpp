#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitAttackExperienceModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23553f0
    static const char * GetTypeName();
    // XP2 declaration 0x2355400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355410
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355490
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23554b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
