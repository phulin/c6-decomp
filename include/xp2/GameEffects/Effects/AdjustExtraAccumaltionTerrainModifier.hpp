#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraAccumaltionTerrainModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d01c0
    static const char * GetTypeName();
    // XP2 declaration 0x23d01d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24378d0
    virtual ~AdjustExtraAccumaltionTerrainModifier();
    // XP2 declaration 0x25f1ae0
    AdjustExtraAccumaltionTerrainModifier();
private:
    int m_Amount;  // 0x8
    GameCore::TerrainTypes m_TerrainType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
