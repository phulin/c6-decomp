#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitIgnoreTerrainCost : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358c00
    static const char * GetTypeName();
    // XP2 declaration 0x2358c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433200
    virtual ~AdjustUnitIgnoreTerrainCost();
    // XP2 declaration 0x24bf330
    AdjustUnitIgnoreTerrainCost();
private:
    bool m_Ignore;  // 0x8
    int m_Type;  // 0xc
    bool m_IsTerrain;  // 0x10
    bool m_IsFeature;  // 0x11
};

} // namespace xp2::GameEffects::Effects
