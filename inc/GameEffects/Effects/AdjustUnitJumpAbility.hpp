#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitJumpAbility final : public GameEffects::Effects::UnitEffect {
    int m_iJumpRange;
public:
    // XP2 declaration 0x23d8210
    static const char * GetTypeName();
    // XP2 declaration 0x23d8220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8230
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d82b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d82d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
