#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

namespace GameEffects::Requirements {

class SimpleRequirement : public GameEffects::IRequirement {
    int m_Id;
    bool m_IsActive;
    GameEffects::RequirementDefinitionReference m_Definition;
    GameEffects::ModifierObjectReference m_Context;
    GameEffects::ModifierObjectReference m_Subject;
    GameEffects::IRequirement::OnStateChangedEvent m_OnStateChanged;
    GameEffects::RequirementState m_State;
    mutable std::string m_String;
public:
    // XP2 declaration 0x233aae0
    SimpleRequirement();
    SimpleRequirement(const GameEffects::Requirements::SimpleRequirement &);
    SimpleRequirement(GameEffects::Requirements::SimpleRequirement &&);
    GameEffects::Requirements::SimpleRequirement & operator=(const GameEffects::Requirements::SimpleRequirement &);
    GameEffects::Requirements::SimpleRequirement & operator=(GameEffects::Requirements::SimpleRequirement &&);
    // XP2 declaration 0x233abb0
    // XP2 declaration 0x23f8ad0
    virtual ~SimpleRequirement();
    // XP2 declaration 0x233abc0
    virtual int GetInstanceId() const;
    // XP2 declaration 0x233abd0
    virtual void SetInstanceId(int id);
    // XP2 declaration 0x233abe0
    virtual bool Initialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x233ad80
    virtual const GameEffects::RequirementDefinitionReference & GetDefinition() const;
    // XP2 declaration 0x233ad90
    virtual const GameEffects::ModifierObjectReference & GetContext() const final;
    // XP2 declaration 0x2339b70
    virtual const GameEffects::ModifierObjectReference & GetSubject() const final;
    // XP2 declaration 0x233ada0
    virtual GameEffects::RequirementState GetState();
    // XP2 declaration 0x233ad30
    virtual void ForceState(GameEffects::RequirementState state);
    // XP2 declaration 0x233adb0
    virtual bool IsMet() const;
    // XP2 declaration 0x233adc0
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x233ad20
    virtual void Activate();
    // XP2 declaration 0x233aba0
    virtual void Deactivate();
    // XP2 declaration 0x233ade0
    virtual bool IsActive() const;
    // XP2 declaration 0x233adf0
    virtual bool IsEphemeral() const;
    // XP2 declaration 0x233a290
    void Invalidate();
    // XP2 declaration 0x233ae00
    virtual GameEffects::IRequirement::OnStateChangedEvent & GetOnStateChanged();
    // XP2 declaration 0x233ae10
    virtual GameEffects::RequirementReferenceList GetInnerRequirements() const;
    // XP2 declaration 0x233ae20
    virtual GameEffects::RequirementSetReferenceList GetInnerRequirementSets() const;
    // XP2 declaration 0x23396e0
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x233ae30
    virtual const std::string & ToString() const;
    // XP2 declaration 0x233b050
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x233b120
    static GameEffects::RequirementState Inverse(GameEffects::RequirementState state);
    // XP2 declaration 0x233b140
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    virtual GameEffects::RequirementState Test() = 0;
    // XP2 declaration 0x233b060
    void SetState(GameEffects::RequirementState state, bool bDispatchifChanged);
    // XP2 declaration 0x233ad40
    void SetState(bool bDispatchifChanged);
public:
    // XP2 declaration 0x24269d0
    // XP2 declaration 0x2426a00
    template<class MethodT0>
    MethodT0 * CascadeQueryInterface();
};

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24269d0
// Linux XP2 RVA 0x2426a00
template<class Interface>
Interface* SimpleRequirement::CascadeQueryInterface() {
    if (auto* subject = GetSubject()->TryQueryInterface<Interface>()) {
        return subject;
    }
    return GetContext()->TryQueryInterface<Interface>();
}

} // namespace GameEffects::Requirements
