#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnemyTerritoryStartMovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d7d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438570
    virtual ~AdjustUnitEnemyTerritoryStartMovement();
    // XP2 declaration 0x2612880
    AdjustUnitEnemyTerritoryStartMovement();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
