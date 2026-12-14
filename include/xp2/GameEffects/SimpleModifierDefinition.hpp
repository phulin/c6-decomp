#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierDefinition.hpp"

namespace xp2::GameEffects {

class SimpleModifierDefinition : public GameEffects::IModifierDefinition {
public:
    // XP2 declaration 0x2430c20
    // XP2 declaration 0x2430c60
    virtual ~SimpleModifierDefinition();
private:
    GameEffects::ModifierId m_Id;  // 0x18
    GameEffects::ModifierTypeId m_TypeId;  // 0x30
    GameEffects::ModifierFlags m_Flags;  // 0x34
    GameEffects::ArgumentList m_Arguments;  // 0x38
    GameEffects::RequirementSetId m_OwnerRequirementSetId;  // 0x50
    GameEffects::RequirementSetId m_SubjectRequirementSetId;  // 0x68
    uint16_t m_OwnerStackLimit;  // 0x80
    uint16_t m_SubjectStackLimit;  // 0x82
};

} // namespace xp2::GameEffects
