#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitBypassWallsPromotionClass : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7890
    static const char * GetTypeName();
    // XP2 declaration 0x23d78a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24384a0
    virtual ~AdjustUnitBypassWallsPromotionClass();
    // XP2 declaration 0x2610da0
    AdjustUnitBypassWallsPromotionClass();
private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
