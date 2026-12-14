#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerUnitWonderPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2351f60
    static const char * GetTypeName();
    // XP2 declaration 0x2351f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24325f0
    virtual ~AdjustPlayerUnitWonderPercent();
    // XP2 declaration 0x24a2ce0
    AdjustPlayerUnitWonderPercent();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
