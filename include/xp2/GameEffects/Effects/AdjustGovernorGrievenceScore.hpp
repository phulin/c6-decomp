#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernorGrievenceScore : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23d0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a00
    virtual ~AdjustGovernorGrievenceScore();
    // XP2 declaration 0x25f4850
    AdjustGovernorGrievenceScore();
private:
    int m_Score;  // 0x8
    int m_Turns;  // 0xc
};

} // namespace xp2::GameEffects::Effects
