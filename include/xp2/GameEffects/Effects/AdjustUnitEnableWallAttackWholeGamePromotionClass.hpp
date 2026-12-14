#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGamePromotionClass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d7ca0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438550
    virtual ~AdjustUnitEnableWallAttackWholeGamePromotionClass();
    // XP2 declaration 0x2612320
    AdjustUnitEnableWallAttackWholeGamePromotionClass();
private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
