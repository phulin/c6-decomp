#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCorpsArmyModifiedStrength : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a4190
    static const char * GetTypeName();
    // XP2 declaration 0x23a41a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435cf0
    virtual ~AdjustCorpsArmyModifiedStrength();
    // XP2 declaration 0x257fe30
    AdjustCorpsArmyModifiedStrength();
private:
    bool m_bCorps;  // 0x8
    GameCore::DomainTypes m_eDomain;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
