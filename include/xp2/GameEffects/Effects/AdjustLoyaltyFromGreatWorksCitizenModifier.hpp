#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustLoyaltyFromGreatWorksCitizenModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d1ce0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b40
    virtual ~AdjustLoyaltyFromGreatWorksCitizenModifier();
    // XP2 declaration 0x25f7e90
    AdjustLoyaltyFromGreatWorksCitizenModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
