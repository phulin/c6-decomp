#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSettledForeignContinentUnitClass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d6b40
    static const char * GetTypeName();
    // XP2 declaration 0x23d6b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438300
    virtual ~AdjustSettledForeignContinentUnitClass();
    // XP2 declaration 0x260c7c0
    AdjustSettledForeignContinentUnitClass();
private:
    GameCore::UnitPromotionClassTypes m_eClass;  // 0x8
};

} // namespace xp2::GameEffects::Effects
