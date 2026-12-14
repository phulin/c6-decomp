#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWarWeariness : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x235c440
    static const char * GetTypeName();
    // XP2 declaration 0x235c450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433880
    virtual ~AdjustWarWeariness();
    // XP2 declaration 0x24ccba0
    AdjustWarWeariness();
private:
    bool m_bEnemy;  // 0x8
    bool m_bDomestic;  // 0x9
    bool m_bOverall;  // 0xa
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
