#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Requirements {

class ConstRequirement : public GameEffects::IRequirement {
    int m_Id;
    GameEffects::RequirementDefinitionReference m_Definition;
    GameEffects::ModifierObjectReference m_Context;
    GameEffects::ModifierObjectReference m_Subject;
    GameEffects::IRequirement::OnStateChangedEvent m_OnStateChanged;
    GameEffects::RequirementState m_State;
    mutable std::string m_String;
public:
    // XP2 declaration 0x233a400
    ConstRequirement();
    ConstRequirement(const GameEffects::Requirements::ConstRequirement &);
    ConstRequirement(GameEffects::Requirements::ConstRequirement &&);
    GameEffects::Requirements::ConstRequirement & operator=(const GameEffects::Requirements::ConstRequirement &);
    GameEffects::Requirements::ConstRequirement & operator=(GameEffects::Requirements::ConstRequirement &&);
    // XP2 declaration 0x2430ba0
    // XP2 declaration 0x2436f40
    virtual ~ConstRequirement() = default;
    // XP2 declaration 0x233a4c0
    virtual bool Initialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x233a5c0
    virtual int GetInstanceId() const;
    // XP2 declaration 0x233a5d0
    virtual void SetInstanceId(int id);
    // XP2 declaration 0x233a5e0
    virtual const GameEffects::RequirementDefinitionReference & GetDefinition() const;
    // XP2 declaration 0x233a5f0
    virtual const GameEffects::ModifierObjectReference & GetContext() const final;
    // XP2 declaration 0x233a600
    virtual const GameEffects::ModifierObjectReference & GetSubject() const final;
    // XP2 declaration 0x233a610
    virtual GameEffects::RequirementState GetState();
    // XP2 declaration 0x233a620
    virtual void ForceState(GameEffects::RequirementState state);
    // XP2 declaration 0x233a630
    virtual bool IsMet() const;
    // XP2 declaration 0x233a640
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x233a670
    virtual void Activate();
    // XP2 declaration 0x233a680
    virtual void Deactivate();
    // XP2 declaration 0x233a690
    virtual bool IsActive() const;
    // XP2 declaration 0x233a6a0
    virtual bool IsEphemeral() const;
    // XP2 declaration 0x233a6b0
    virtual GameEffects::IRequirement::OnStateChangedEvent & GetOnStateChanged();
    // XP2 declaration 0x233a6c0
    virtual GameEffects::RequirementReferenceList GetInnerRequirements() const;
    // XP2 declaration 0x233a6d0
    virtual GameEffects::RequirementSetReferenceList GetInnerRequirementSets() const;
    // XP2 declaration 0x233a6e0
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x233a7c0
    virtual const std::string & ToString() const;
    // XP2 declaration 0x233a9e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x233a9f0
    static GameEffects::RequirementState Inverse(GameEffects::RequirementState state);
    // XP2 declaration 0x233aa10
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2338cd0
    void SetState(GameEffects::RequirementState state);
};

} // namespace GameEffects::Requirements
