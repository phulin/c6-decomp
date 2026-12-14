#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AttachModifierIfPromotionClassMatches : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d8c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438740
    // XP2 declaration 0x2438770
    virtual ~AttachModifierIfPromotionClassMatches();
    // XP2 declaration 0x2616e80
    AttachModifierIfPromotionClassMatches();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassType;  // 0x10
    GameEffects::ModifierId m_ModifierId;  // 0x18
};

} // namespace xp2::GameEffects::Effects
