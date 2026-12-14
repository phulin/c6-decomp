#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirementSet.hpp"

namespace xp2::GameEffects::RequirementSets {

class SimpleRequirementSet : public GameEffects::IRequirementSet {
public:
    // XP2 declaration 0x2336710
    virtual ~SimpleRequirementSet();
    // XP2 declaration 0x23372b0
    // DWARF: virtual const std::__1::string & ToString() const;
    virtual const xp2::Type<"std::__1::string"> & ToString() const;
    // XP2 declaration 0x23374e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    int m_Id;  // 0x18
    GameEffects::RequirementSetDefinitionReference m_Definition;  // 0x20
    GameEffects::ModifierObjectReference m_Context;  // 0x30
    GameEffects::ModifierObjectReference m_Subject;  // 0x40
    GameEffects::RequirementState m_State;  // 0x50
    xp2::Type<"GameEffects::IRequirementSet::OnStateChangedEvent"> m_OnStateChanged;  // 0x58
    GameEffects::RequirementReferenceList m_Requirements;  // 0x70
    xp2::Type<"GameEffects::RequirementSets::SimpleRequirementSet::RequirementHandleVector"> m_RequirementHandles;  // 0x88
    xp2::Type<"std::__1::string"> m_String;  // 0xa0
};

} // namespace xp2::GameEffects::RequirementSets
