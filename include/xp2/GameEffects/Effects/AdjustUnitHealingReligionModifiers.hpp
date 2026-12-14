#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitHealingReligionModifiers : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23583f0
    static const char * GetTypeName();
    // XP2 declaration 0x2358400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433120
    virtual ~AdjustUnitHealingReligionModifiers();
    // XP2 declaration 0x24bcd90
    AdjustUnitHealingReligionModifiers();
private:
    int m_Amount;  // 0x8
    GameCore::TerritoryTypes m_Territory;  // 0xc
};

} // namespace xp2::GameEffects::Effects
