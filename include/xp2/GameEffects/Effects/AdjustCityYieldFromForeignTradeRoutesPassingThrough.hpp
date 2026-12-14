#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldFromForeignTradeRoutesPassingThrough : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2349050
    static const char * GetTypeName();
    // XP2 declaration 0x2349060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431690
    virtual ~AdjustCityYieldFromForeignTradeRoutesPassingThrough();
    // XP2 declaration 0x247d6d0
    AdjustCityYieldFromForeignTradeRoutesPassingThrough();
private:
    int m_iAmount;  // 0x8
    GameCore::YieldTypes m_eYield;  // 0xc
};

} // namespace xp2::GameEffects::Effects
