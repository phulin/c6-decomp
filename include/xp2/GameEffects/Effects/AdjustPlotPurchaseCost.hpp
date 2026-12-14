#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlotPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2352df0
    static const char * GetTypeName();
    // XP2 declaration 0x2352e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432780
    virtual ~AdjustPlotPurchaseCost();
    // XP2 declaration 0x24a6b90
    AdjustPlotPurchaseCost();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
