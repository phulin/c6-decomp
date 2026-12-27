#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnemyTerritoryStartMovement final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23d7d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d7d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7d90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7e10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7e30
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
