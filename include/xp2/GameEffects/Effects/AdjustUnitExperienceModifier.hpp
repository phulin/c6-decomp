#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitExperienceModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23575a0
    static const char * GetTypeName();
    // XP2 declaration 0x23575b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432f50
    virtual ~AdjustUnitExperienceModifier();
    // XP2 declaration 0x24b87b0
    AdjustUnitExperienceModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
