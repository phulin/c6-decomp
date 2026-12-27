#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitNeighborCombatModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x2359b50
    static const char * GetTypeName();
    // XP2 declaration 0x2359b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359b70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359bf0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359c10
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
