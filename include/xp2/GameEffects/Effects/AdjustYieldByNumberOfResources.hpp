#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustYieldByNumberOfResources : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235cdb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433920
    virtual ~AdjustYieldByNumberOfResources();
    // XP2 declaration 0x24ce680
    AdjustYieldByNumberOfResources();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
