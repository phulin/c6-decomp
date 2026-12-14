#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantImprovementAdjacentYields : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23ae1f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d50
    virtual ~GrantImprovementAdjacentYields();
    // XP2 declaration 0x25a14b0
    GrantImprovementAdjacentYields();
private:
    int m_iScalingFactor;  // 0x8
};

} // namespace xp2::GameEffects::Effects
