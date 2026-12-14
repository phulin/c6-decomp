#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddReligiousBuildingMultiplier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2344490
    static const char * GetTypeName();
    // XP2 declaration 0x23444a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430f30
    virtual ~AddReligiousBuildingMultiplier();
    // XP2 declaration 0x246b590
    AddReligiousBuildingMultiplier();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_iMultiplier;  // 0xc
    bool m_bFounder;  // 0x10
};

} // namespace xp2::GameEffects::Effects
