#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantPlayerYieldUnitCost final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_Yield;
    int m_UnitCostPercent;
public:
    // XP2 declaration 0x236c2f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c310
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c3d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236c530
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
