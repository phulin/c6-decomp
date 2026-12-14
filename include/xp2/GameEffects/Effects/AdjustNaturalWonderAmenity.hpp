#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNaturalWonderAmenity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d21a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d21b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ba0
    virtual ~AdjustNaturalWonderAmenity();
    // XP2 declaration 0x25f8eb0
    AdjustNaturalWonderAmenity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
