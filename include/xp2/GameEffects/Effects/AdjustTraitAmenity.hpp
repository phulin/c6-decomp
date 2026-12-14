#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTraitAmenity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a8f30
    static const char * GetTypeName();
    // XP2 declaration 0x23a8f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436490
    virtual ~AdjustTraitAmenity();
    // XP2 declaration 0x2593840
    AdjustTraitAmenity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
