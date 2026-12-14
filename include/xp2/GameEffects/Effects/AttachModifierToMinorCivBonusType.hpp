#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AttachModifierToMinorCivBonusType : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23d8fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438790
    // XP2 declaration 0x24387c0
    virtual ~AttachModifierToMinorCivBonusType();
    // XP2 declaration 0x2617400
    AttachModifierToMinorCivBonusType();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameCore::MinorCivBonusTypes m_MinorCivBonusType;  // 0x10
    GameEffects::ModifierId m_ModifierId;  // 0x18
};

} // namespace xp2::GameEffects::Effects
