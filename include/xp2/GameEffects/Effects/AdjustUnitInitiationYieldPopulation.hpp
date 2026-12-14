#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitInitiationYieldPopulation : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d80f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24385f0
    virtual ~AdjustUnitInitiationYieldPopulation();
    // XP2 declaration 0x2613e00
    AdjustUnitInitiationYieldPopulation();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
