#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEraScorePerUnitPromotionEarned : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a74b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a74c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436250
    virtual ~AdjustPlayerEraScorePerUnitPromotionEarned();
    // XP2 declaration 0x258d650
    AdjustPlayerEraScorePerUnitPromotionEarned();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
