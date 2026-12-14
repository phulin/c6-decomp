#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerUnitProjectPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a82e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a82f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436390
    virtual ~AdjustPlayerUnitProjectPercent();
    // XP2 declaration 0x2590c50
    AdjustPlayerUnitProjectPercent();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
