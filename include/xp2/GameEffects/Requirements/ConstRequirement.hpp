#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class ConstRequirement : public GameEffects::IRequirement {
public:
    // XP2 declaration 0x233a7c0
    // DWARF: virtual const std::__1::string & ToString() const;
    virtual const xp2::Type<"std::__1::string"> & ToString() const;
    // XP2 declaration 0x233a9e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2430ba0
    // XP2 declaration 0x2436f40
    virtual ~ConstRequirement();
private:
    int m_Id;  // 0x18
    GameEffects::RequirementDefinitionReference m_Definition;  // 0x20
    GameEffects::ModifierObjectReference m_Context;  // 0x30
    GameEffects::ModifierObjectReference m_Subject;  // 0x40
    xp2::Type<"GameEffects::IRequirement::OnStateChangedEvent"> m_OnStateChanged;  // 0x50
    GameEffects::RequirementState m_State;  // 0x68
    xp2::Type<"std::__1::string"> m_String;  // 0x70
};

} // namespace xp2::GameEffects::Requirements
