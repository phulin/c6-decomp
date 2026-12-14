#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitFriendlyTerritoryStartMovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357ad0
    static const char * GetTypeName();
    // XP2 declaration 0x2357ae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433040
    virtual ~AdjustUnitFriendlyTerritoryStartMovement();
    // XP2 declaration 0x24ba7f0
    AdjustUnitFriendlyTerritoryStartMovement();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
