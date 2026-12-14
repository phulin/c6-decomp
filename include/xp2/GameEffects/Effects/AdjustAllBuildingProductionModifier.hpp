#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllBuildingProductionModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a1690
    static const char * GetTypeName();
    // XP2 declaration 0x23a16a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435810
    virtual ~AdjustAllBuildingProductionModifier();
    // XP2 declaration 0x2573c10
    AdjustAllBuildingProductionModifier();
private:
    int m_Amount;  // 0x8
    bool m_bIsWonder;  // 0xc
};

} // namespace xp2::GameEffects::Effects
