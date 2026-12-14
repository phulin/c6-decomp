#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class SimpleRequirement : public GameEffects::IRequirement {
public:
    // XP2 declaration 0x233abb0
    virtual ~SimpleRequirement();
    // XP2 declaration 0x233ae30
    // DWARF: virtual const std::__1::string & ToString() const;
    virtual const xp2::Type<"std::__1::string"> & ToString() const;
    // XP2 declaration 0x233b050
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    int m_Id;  // 0x18
    bool m_IsActive;  // 0x1c
    GameEffects::RequirementDefinitionReference m_Definition;  // 0x20
    GameEffects::ModifierObjectReference m_Context;  // 0x30
    GameEffects::ModifierObjectReference m_Subject;  // 0x40
    xp2::Type<"GameEffects::IRequirement::OnStateChangedEvent"> m_OnStateChanged;  // 0x50
    GameEffects::RequirementState m_State;  // 0x68
    xp2::Type<"std::__1::string"> m_String;  // 0x70
};

} // namespace xp2::GameEffects::Requirements
