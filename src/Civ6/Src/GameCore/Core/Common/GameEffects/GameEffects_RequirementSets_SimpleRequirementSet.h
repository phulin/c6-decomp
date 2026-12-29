#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameEffects { struct RequirementSetParameters; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::RequirementSets {

class SimpleRequirementSet : public GameEffects::IRequirementSet {
    using RequirementHandleVector = std::vector<GameCore::Message::Handle, GameEffects::Memory::Allocator<GameCore::Message::Handle> >;
    int m_Id;
    GameEffects::RequirementSetDefinitionReference m_Definition;
    GameEffects::ModifierObjectReference m_Context;
    GameEffects::ModifierObjectReference m_Subject;
    GameEffects::RequirementState m_State;
    GameEffects::IRequirementSet::OnStateChangedEvent m_OnStateChanged;
    GameEffects::RequirementReferenceList m_Requirements;
    GameEffects::RequirementSets::SimpleRequirementSet::RequirementHandleVector m_RequirementHandles;
    mutable std::string m_String;
public:
    // XP2 declaration 0x2336430
    SimpleRequirementSet();
    SimpleRequirementSet(const GameEffects::RequirementSets::SimpleRequirementSet &);
    SimpleRequirementSet(GameEffects::RequirementSets::SimpleRequirementSet &&);
    GameEffects::RequirementSets::SimpleRequirementSet & operator=(const GameEffects::RequirementSets::SimpleRequirementSet &);
    GameEffects::RequirementSets::SimpleRequirementSet & operator=(GameEffects::RequirementSets::SimpleRequirementSet &&);
    // XP2 declaration 0x2336710
    // XP2 declaration 0x23f88b0
    virtual ~SimpleRequirementSet();
    // XP2 declaration 0x2336720
    virtual bool Initialize(const GameEffects::RequirementSetParameters & parameters);
    // XP2 declaration 0x2336eb0
    virtual void Attach();
    // XP2 declaration 0x2337080
    virtual void Detach();
    // XP2 declaration 0x2337100
    virtual int GetInstanceId() const;
    // XP2 declaration 0x2337110
    virtual void SetInstanceId(int id);
    // XP2 declaration 0x2337120
    virtual const GameEffects::RequirementSetDefinitionReference & GetDefinition() const;
    // XP2 declaration 0x2337130
    virtual const GameEffects::ModifierObjectReference & GetContext() const;
    // XP2 declaration 0x2337140
    virtual const GameEffects::ModifierObjectReference & GetSubject() const;
    // XP2 declaration 0x2337150
    virtual GameEffects::RequirementState GetState();
    // XP2 declaration 0x2337160
    virtual bool IsMet() const;
    // XP2 declaration 0x2337170
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x2337180
    virtual bool IsTriggered() const;
    // XP2 declaration 0x2337190
    virtual void ResetTrigger();
    // XP2 declaration 0x23371a0
    virtual GameEffects::IRequirementSet::OnStateChangedEvent & GetOnStateChanged();
    // XP2 declaration 0x23371b0
    virtual const GameEffects::RequirementReferenceList & GetRequirements() const;
    // XP2 declaration 0x23371c0
    virtual bool Has(GameEffects::RequirementReference requirement) const;
    // XP2 declaration 0x2337210
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x23372b0
    virtual const std::string & ToString() const;
    // XP2 declaration 0x23374e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x2337000
    void SetState(GameEffects::RequirementState state, bool bDispatchIfChanged);
    // XP2 declaration 0x23374f0
    void OnStateInvalid();
    // XP2 declaration 0x2337510
    void RequirementChangedState(GameEffects::RequirementState inner_state);
    // XP2 declaration 0x2336530
    void RemoveAllRequirements();
    // XP2 declaration 0x23375b0
    void RemoveRequirement(const GameEffects::RequirementReference & requirement);
    virtual GameEffects::RequirementState Test() = 0;
};

} // namespace GameEffects::RequirementSets
