#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitRaiding : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235ae40
    static const char * GetTypeName();
    // XP2 declaration 0x235ae50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433600
    virtual ~AdjustUnitRaiding();
    // XP2 declaration 0x24c7010
    AdjustUnitRaiding();
private:
    bool m_bCanRaid;  // 0x8
    int m_iRaidBonus;  // 0xc
};

} // namespace xp2::GameEffects::Effects
