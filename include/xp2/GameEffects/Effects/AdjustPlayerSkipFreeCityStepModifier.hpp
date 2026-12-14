#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerSkipFreeCityStepModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d5030
    static const char * GetTypeName();
    // XP2 declaration 0x23d5040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438040
    virtual ~AdjustPlayerSkipFreeCityStepModifier();
    // XP2 declaration 0x26051a0
    AdjustPlayerSkipFreeCityStepModifier();
private:
    bool m_Skip;  // 0x8
};

} // namespace xp2::GameEffects::Effects
