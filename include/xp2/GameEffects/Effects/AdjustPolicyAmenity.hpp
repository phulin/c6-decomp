#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPolicyAmenity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2353320
    static const char * GetTypeName();
    // XP2 declaration 0x2353330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24327f0
    virtual ~AdjustPolicyAmenity();
    // XP2 declaration 0x24a7960
    AdjustPolicyAmenity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
