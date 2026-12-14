#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWonderYieldChange : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235cc90
    static const char * GetTypeName();
    // XP2 declaration 0x235cca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433900
    virtual ~AdjustWonderYieldChange();
    // XP2 declaration 0x24ce120
    AdjustWonderYieldChange();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
