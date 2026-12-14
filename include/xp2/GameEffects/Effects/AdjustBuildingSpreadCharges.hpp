#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingSpreadCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23455b0
    static const char * GetTypeName();
    // XP2 declaration 0x23455c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24310c0
    virtual ~AdjustBuildingSpreadCharges();
    // XP2 declaration 0x246f180
    AdjustBuildingSpreadCharges();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
