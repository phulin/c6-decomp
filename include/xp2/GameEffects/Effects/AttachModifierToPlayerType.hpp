#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AttachModifierToPlayerType : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23d9450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24387e0
    // XP2 declaration 0x2438810
    virtual ~AttachModifierToPlayerType();
    // XP2 declaration 0x2617980
    AttachModifierToPlayerType();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameCore::PlayerTypes m_PlayerID;  // 0x10
    GameEffects::ModifierId m_ModifierId;  // 0x18
};

} // namespace xp2::GameEffects::Effects
