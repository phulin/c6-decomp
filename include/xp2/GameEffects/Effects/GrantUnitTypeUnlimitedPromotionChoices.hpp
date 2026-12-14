#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitTypeUnlimitedPromotionChoices : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236e7b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e7c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24349f0
    virtual ~GrantUnitTypeUnlimitedPromotionChoices();
    // XP2 declaration 0x24f1a90
    GrantUnitTypeUnlimitedPromotionChoices();
private:
    GameCore::UnitTypes m_UnitType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
