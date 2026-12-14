#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWMDMaintenanceModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a9e70
    static const char * GetTypeName();
    // XP2 declaration 0x23a9e80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436680
    virtual ~AdjustWMDMaintenanceModifier();
    // XP2 declaration 0x25973b0
    AdjustWMDMaintenanceModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
