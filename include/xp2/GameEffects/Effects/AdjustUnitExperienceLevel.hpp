#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitExperienceLevel : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357490
    static const char * GetTypeName();
    // XP2 declaration 0x23574a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f30
    virtual ~AdjustUnitExperienceLevel();
    // XP2 declaration 0x24b8250
    AdjustUnitExperienceLevel();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
