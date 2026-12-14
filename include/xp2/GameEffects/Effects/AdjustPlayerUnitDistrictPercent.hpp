#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerUnitDistrictPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24325b0
    virtual ~AdjustPlayerUnitDistrictPercent();
    // XP2 declaration 0x24a2220
    AdjustPlayerUnitDistrictPercent();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
