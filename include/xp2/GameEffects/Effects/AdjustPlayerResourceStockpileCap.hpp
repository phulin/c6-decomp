#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerResourceStockpileCap : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d4620
    static const char * GetTypeName();
    // XP2 declaration 0x23d4630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f80
    virtual ~AdjustPlayerResourceStockpileCap();
    // XP2 declaration 0x26030c0
    AdjustPlayerResourceStockpileCap();
private:
    GameCore::ResourceTypes m_eResource;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
