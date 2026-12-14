#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernorAlliancePoints : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d0d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d0d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24379e0
    virtual ~AdjustGovernorAlliancePoints();
    // XP2 declaration 0x25f42f0
    AdjustGovernorAlliancePoints();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
