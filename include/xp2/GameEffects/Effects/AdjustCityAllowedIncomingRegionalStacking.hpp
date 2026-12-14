#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAllowedIncomingRegionalStacking : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2810
    static const char * GetTypeName();
    // XP2 declaration 0x23a2820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359d0
    virtual ~AdjustCityAllowedIncomingRegionalStacking();
    // XP2 declaration 0x2577750
    AdjustCityAllowedIncomingRegionalStacking();
private:
    GameCore::YieldTypes m_eYield;  // 0x8
};

} // namespace xp2::GameEffects::Effects
