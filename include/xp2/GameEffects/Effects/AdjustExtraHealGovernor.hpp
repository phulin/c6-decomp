#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraHealGovernor : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d02e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d02f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24378f0
    virtual ~AdjustExtraHealGovernor();
    // XP2 declaration 0x25f2040
    AdjustExtraHealGovernor();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
