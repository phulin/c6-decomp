#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitMaintenanceDiscount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2359520
    static const char * GetTypeName();
    // XP2 declaration 0x2359530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24332b0
    virtual ~AdjustUnitMaintenanceDiscount();
    // XP2 declaration 0x24c08c0
    AdjustUnitMaintenanceDiscount();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
