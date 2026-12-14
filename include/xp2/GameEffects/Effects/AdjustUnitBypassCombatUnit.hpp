#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitBypassCombatUnit : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355950
    static const char * GetTypeName();
    // XP2 declaration 0x2355960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432c60
    virtual ~AdjustUnitBypassCombatUnit();
    // XP2 declaration 0x24b2160
    AdjustUnitBypassCombatUnit();
private:
    int m_Bypass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
