#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligionAwardsEnvoy : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x23536a0
    static const char * GetTypeName();
    // XP2 declaration 0x23536b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432880
    virtual ~AdjustReligionAwardsEnvoy();
    // XP2 declaration 0x24a8980
    AdjustReligionAwardsEnvoy();
private:
    int m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
