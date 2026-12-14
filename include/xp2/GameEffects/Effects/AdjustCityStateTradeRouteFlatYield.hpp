#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityStateTradeRouteFlatYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2347d90
    static const char * GetTypeName();
    // XP2 declaration 0x2347da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24314e0
    virtual ~AdjustCityStateTradeRouteFlatYield();
    // XP2 declaration 0x24794b0
    AdjustCityStateTradeRouteFlatYield();
private:
    GameCore::YieldTypes m_eYieldType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
