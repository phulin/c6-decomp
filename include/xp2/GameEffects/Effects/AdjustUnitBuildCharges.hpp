#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitBuildCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355890
    static const char * GetTypeName();
    // XP2 declaration 0x23558a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432c10
    // XP2 declaration 0x2432c40
    virtual ~AdjustUnitBuildCharges();
    // XP2 declaration 0x24b1c00
    AdjustUnitBuildCharges();
private:
    int m_Amount;  // 0x8
    GameCore::UnitTypes m_UnitTypeIndex;  // 0xc
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
