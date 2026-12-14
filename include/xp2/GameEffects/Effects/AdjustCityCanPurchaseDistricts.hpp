#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityCanPurchaseDistricts : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a2bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a50
    virtual ~AdjustCityCanPurchaseDistricts();
    // XP2 declaration 0x2578cd0
    AdjustCityCanPurchaseDistricts();
private:
    bool b_CanPurchase;  // 0x8
};

} // namespace xp2::GameEffects::Effects
