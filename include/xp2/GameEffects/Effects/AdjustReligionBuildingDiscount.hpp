#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligionBuildingDiscount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23537a0
    static const char * GetTypeName();
    // XP2 declaration 0x23537b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24328a0
    virtual ~AdjustReligionBuildingDiscount();
    // XP2 declaration 0x24a8ee0
    AdjustReligionBuildingDiscount();
private:
    int m_iDiscount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
