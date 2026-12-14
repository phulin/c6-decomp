#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitExertZoc : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23573d0
    static const char * GetTypeName();
    // XP2 declaration 0x23573e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f10
    virtual ~AdjustUnitExertZoc();
    // XP2 declaration 0x24b7cf0
    AdjustUnitExertZoc();
private:
    bool m_Exert;  // 0x8
};

} // namespace xp2::GameEffects::Effects
