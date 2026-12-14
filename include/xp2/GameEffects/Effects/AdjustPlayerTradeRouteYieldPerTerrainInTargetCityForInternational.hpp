#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5bf0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438160
    virtual ~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational();
    // XP2 declaration 0x26081e0
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational();
private:
    int m_Amount;  // 0x8
    bool b_AffectsOrigin;  // 0xc
    bool b_AffectsDestination;  // 0xd
    GameCore::YieldTypes m_YieldType;  // 0x10
    GameCore::TerrainTypes m_TerrainType;  // 0x14
};

} // namespace xp2::GameEffects::Effects
