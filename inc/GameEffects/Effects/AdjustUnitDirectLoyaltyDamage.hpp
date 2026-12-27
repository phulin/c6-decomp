#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitDirectLoyaltyDamage final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23a9350
    static const char * GetTypeName();
    // XP2 declaration 0x23a9360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9370
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a93f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a9410
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
