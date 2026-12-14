#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligiousCombatLoss : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x2353980
    static const char * GetTypeName();
    // XP2 declaration 0x2353990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24328e0
    virtual ~AdjustReligiousCombatLoss();
    // XP2 declaration 0x24a99a0
    AdjustReligiousCombatLoss();
private:
    int m_iReductionPercent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
