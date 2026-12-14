#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5940
    static const char * GetTypeName();
    // XP2 declaration 0x23d5950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438140
    virtual ~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic();
    // XP2 declaration 0x2607c80
    AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic();
private:
    int m_Amount;  // 0x8
    bool b_AffectsOrigin;  // 0xc
    bool b_AffectsDestination;  // 0xd
    GameCore::YieldTypes m_YieldType;  // 0x10
    GameCore::TerrainTypes m_TerrainType;  // 0x14
};

} // namespace xp2::GameEffects::Effects
