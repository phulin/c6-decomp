#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitHealingModifiers : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358160
    static const char * GetTypeName();
    // XP2 declaration 0x2358170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433100
    virtual ~AdjustUnitHealingModifiers();
    // XP2 declaration 0x24bc830
    AdjustUnitHealingModifiers();
private:
    int m_Amount;  // 0x8
    GameCore::TerritoryTypes m_Territory;  // 0xc
};

} // namespace xp2::GameEffects::Effects
