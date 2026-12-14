#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllUnitsPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cd490
    static const char * GetTypeName();
    // XP2 declaration 0x23cd4a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373e0
    // XP2 declaration 0x2437410
    virtual ~AdjustAllUnitsPurchaseCost();
    // XP2 declaration 0x25e4ec0
    AdjustAllUnitsPurchaseCost();
private:
    int m_iAmount;  // 0x8
    bool m_bCivilian;  // 0xc
    xp2::Type<"std::__1::string"> m_UnitDomain;  // 0x10
};

} // namespace xp2::GameEffects::Effects
