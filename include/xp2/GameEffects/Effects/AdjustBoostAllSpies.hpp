#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBoostAllSpies : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23ce190
    static const char * GetTypeName();
    // XP2 declaration 0x23ce1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437510
    virtual ~AdjustBoostAllSpies();
    // XP2 declaration 0x25e79e0
    AdjustBoostAllSpies();
private:
    int m_iAmount;  // 0x8
    bool m_bDefense;  // 0xc
};

} // namespace xp2::GameEffects::Effects
