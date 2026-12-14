#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustImprovementHousing : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234d730
    static const char * GetTypeName();
    // XP2 declaration 0x234d740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ec0
    virtual ~AdjustImprovementHousing();
    // XP2 declaration 0x2490620
    AdjustImprovementHousing();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
