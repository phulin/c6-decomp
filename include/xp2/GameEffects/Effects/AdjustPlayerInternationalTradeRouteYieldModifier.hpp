#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerInternationalTradeRouteYieldModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234ecb0
    static const char * GetTypeName();
    // XP2 declaration 0x234ecc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432120
    // XP2 declaration 0x2432150
    virtual ~AdjustPlayerInternationalTradeRouteYieldModifier();
    // XP2 declaration 0x2496d20
    AdjustPlayerInternationalTradeRouteYieldModifier();
private:
    xp2::Type<"Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0> >"> m_Yields;  // 0x8
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_Amounts;  // 0x20
};

} // namespace xp2::GameEffects::Effects
