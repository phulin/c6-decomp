#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerYieldUnitCost : public GameEffects::Effects::UnitEffect {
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
    // XP2 declaration 0x2434730
    virtual ~GrantPlayerYieldUnitCost();
    // XP2 declaration 0x24ebcd0
    GrantPlayerYieldUnitCost();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_UnitCostPercent;  // 0xc
};

} // namespace xp2::GameEffects::Effects
