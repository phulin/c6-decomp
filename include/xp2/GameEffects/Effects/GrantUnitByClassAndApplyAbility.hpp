#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitByClassAndApplyAbility : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x236d8e0
    static const char * GetTypeName();
    // XP2 declaration 0x236d8f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434920
    // XP2 declaration 0x2434950
    virtual ~GrantUnitByClassAndApplyAbility();
    // XP2 declaration 0x24effa0
    GrantUnitByClassAndApplyAbility();
private:
    GameCore::UnitPromotionClassTypes m_eClass;  // 0x8
    GameEffects::Instance * m_pGameEffects;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x18
    GameEffects::ModifierId m_ModifierId;  // 0x28
};

} // namespace xp2::GameEffects::Effects
