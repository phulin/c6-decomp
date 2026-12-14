#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitTerrainYield : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236e590
    static const char * GetTypeName();
    // XP2 declaration 0x236e5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24349d0
    virtual ~GrantUnitTerrainYield();
    // XP2 declaration 0x24f1530
    GrantUnitTerrainYield();
private:
    GameCore::TerrainTypes m_TerrainType;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
