#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPolicyHousing : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2353400
    static const char * GetTypeName();
    // XP2 declaration 0x2353410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432810
    virtual ~AdjustPolicyHousing();
    // XP2 declaration 0x24a7ec0
    AdjustPolicyHousing();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
