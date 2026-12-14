#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGainsFounderBeliefMajorityReligion : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234caa0
    static const char * GetTypeName();
    // XP2 declaration 0x234cab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d60
    virtual ~AdjustGainsFounderBeliefMajorityReligion();
    // XP2 declaration 0x248caa0
    AdjustGainsFounderBeliefMajorityReligion();
private:
    bool m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
