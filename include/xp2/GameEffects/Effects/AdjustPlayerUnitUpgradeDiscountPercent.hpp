#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerUnitUpgradeDiscountPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351e80
    static const char * GetTypeName();
    // XP2 declaration 0x2351e90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24325d0
    virtual ~AdjustPlayerUnitUpgradeDiscountPercent();
    // XP2 declaration 0x24a2780
    AdjustPlayerUnitUpgradeDiscountPercent();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
