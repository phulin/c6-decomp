#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitCombatStrength : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355e40
    static const char * GetTypeName();
    // XP2 declaration 0x2355e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432d00
    virtual ~AdjustUnitCombatStrength();
    // XP2 declaration 0x24b3c40
    AdjustUnitCombatStrength();
private:
    int m_iAmount;  // 0x8
    GameEffects::Effects::StrengthTypes m_eType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
