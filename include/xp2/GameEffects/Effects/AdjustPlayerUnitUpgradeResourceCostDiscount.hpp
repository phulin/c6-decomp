#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerUnitUpgradeResourceCostDiscount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5ea0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5eb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438180
    virtual ~AdjustPlayerUnitUpgradeResourceCostDiscount();
    // XP2 declaration 0x2608740
    AdjustPlayerUnitUpgradeResourceCostDiscount();
private:
    int m_iCostDiscount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
