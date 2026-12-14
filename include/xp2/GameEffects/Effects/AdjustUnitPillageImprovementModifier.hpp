#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPillageImprovementModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a9800
    static const char * GetTypeName();
    // XP2 declaration 0x23a9810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24365f0
    virtual ~AdjustUnitPillageImprovementModifier();
    // XP2 declaration 0x2596360
    AdjustUnitPillageImprovementModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
