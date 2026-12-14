#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictExtraRegionalYield : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a660
    static const char * GetTypeName();
    // XP2 declaration 0x234a670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431920
    virtual ~AdjustDistrictExtraRegionalYield();
    // XP2 declaration 0x2482e90
    AdjustDistrictExtraRegionalYield();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
