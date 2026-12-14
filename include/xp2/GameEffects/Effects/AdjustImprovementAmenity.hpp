#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustImprovementAmenity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a5420
    static const char * GetTypeName();
    // XP2 declaration 0x23a5430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435eb0
    virtual ~AdjustImprovementAmenity();
    // XP2 declaration 0x2583a70
    AdjustImprovementAmenity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
