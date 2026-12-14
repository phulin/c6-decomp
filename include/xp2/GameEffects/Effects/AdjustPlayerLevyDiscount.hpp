#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerLevyDiscount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234f340
    static const char * GetTypeName();
    // XP2 declaration 0x234f350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24321d0
    virtual ~AdjustPlayerLevyDiscount();
    // XP2 declaration 0x24982e0
    AdjustPlayerLevyDiscount();
private:
    int m_iPercent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
