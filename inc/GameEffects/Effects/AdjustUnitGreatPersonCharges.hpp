#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitGreatPersonCharges final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2357f80
    static const char * GetTypeName();
    // XP2 declaration 0x2357f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357fa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358020
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2358040
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
