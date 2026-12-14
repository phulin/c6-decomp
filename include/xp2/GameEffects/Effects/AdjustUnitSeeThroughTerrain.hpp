#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSeeThroughTerrain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b3b0
    static const char * GetTypeName();
    // XP2 declaration 0x235b3c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24336a0
    virtual ~AdjustUnitSeeThroughTerrain();
    // XP2 declaration 0x24c8af0
    AdjustUnitSeeThroughTerrain();
private:
    int m_bCanSee;  // 0x8
};

} // namespace xp2::GameEffects::Effects
