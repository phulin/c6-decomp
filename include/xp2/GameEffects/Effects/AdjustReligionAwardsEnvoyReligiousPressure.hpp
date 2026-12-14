#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligionAwardsEnvoyReligiousPressure : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x23a8610
    static const char * GetTypeName();
    // XP2 declaration 0x23a8620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363f0
    virtual ~AdjustReligionAwardsEnvoyReligiousPressure();
    // XP2 declaration 0x2591cb0
    AdjustReligionAwardsEnvoyReligiousPressure();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
