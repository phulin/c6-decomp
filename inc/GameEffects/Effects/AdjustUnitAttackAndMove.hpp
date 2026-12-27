#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitAttackAndMove final : public GameEffects::Effects::UnitEffect {
    bool m_CanMove;
public:
    // XP2 declaration 0x2355330
    static const char * GetTypeName();
    // XP2 declaration 0x2355340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355350
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23553b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23553d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
