#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSupportBonusModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b850
    static const char * GetTypeName();
    // XP2 declaration 0x235b860
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433750
    virtual ~AdjustUnitSupportBonusModifier();
    // XP2 declaration 0x24ca070
    AdjustUnitSupportBonusModifier();
private:
    int m_Percent;  // 0x8
};

} // namespace xp2::GameEffects::Effects
