#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttackPromotionClass : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438510
    virtual ~AdjustUnitEnableWallAttackPromotionClass();
    // XP2 declaration 0x2611860
    AdjustUnitEnableWallAttackPromotionClass();
private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
