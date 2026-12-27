#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitFightWhileEmbarked final : public GameEffects::Effects::UnitEffect {
    int m_bCanFight;
public:
    // XP2 declaration 0x23d7e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d7e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7e70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7ee0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7f10
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
