#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitAttackExperienceModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23553f0
    static const char * GetTypeName();
    // XP2 declaration 0x2355400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432bb0
    virtual ~AdjustUnitAttackExperienceModifier();
    // XP2 declaration 0x24b0be0
    AdjustUnitAttackExperienceModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
