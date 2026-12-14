#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFeatureNoImprovementAppealGovernor : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d03c0
    static const char * GetTypeName();
    // XP2 declaration 0x23d03d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437910
    virtual ~AdjustFeatureNoImprovementAppealGovernor();
    // XP2 declaration 0x25f25a0
    AdjustFeatureNoImprovementAppealGovernor();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
