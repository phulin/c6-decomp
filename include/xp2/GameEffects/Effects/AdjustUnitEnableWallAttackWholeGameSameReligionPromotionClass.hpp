#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2356f70
    static const char * GetTypeName();
    // XP2 declaration 0x2356f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e40
    virtual ~AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass();
    // XP2 declaration 0x24b6210
    AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass();
private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
