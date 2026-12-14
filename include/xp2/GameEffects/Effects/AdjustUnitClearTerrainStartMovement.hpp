#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitClearTerrainStartMovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2355be0
    static const char * GetTypeName();
    // XP2 declaration 0x2355bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432cc0
    virtual ~AdjustUnitClearTerrainStartMovement();
    // XP2 declaration 0x24b3180
    AdjustUnitClearTerrainStartMovement();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
