#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerMajorTradePartner : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23496b0
    static const char * GetTypeName();
    // XP2 declaration 0x23496c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431740
    virtual ~AdjustCityYieldPerMajorTradePartner();
    // XP2 declaration 0x247ed20
    AdjustCityYieldPerMajorTradePartner();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
