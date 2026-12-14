#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerLeviedUnitUpgradeDiscountPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3d40
    static const char * GetTypeName();
    // XP2 declaration 0x23d3d50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ea0
    virtual ~AdjustPlayerLeviedUnitUpgradeDiscountPercent();
    // XP2 declaration 0x2600af0
    AdjustPlayerLeviedUnitUpgradeDiscountPercent();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
