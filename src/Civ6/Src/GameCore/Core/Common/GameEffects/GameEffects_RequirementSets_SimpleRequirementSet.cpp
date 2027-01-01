#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_SimpleRequirementSet.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include <sstream>

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2336430
SimpleRequirementSet::SimpleRequirementSet()
    : m_Id(-1), m_State(RequirementState::NotMet), m_OnStateChanged() {}

// Linux XP2 RVA 0x23f88b0
SimpleRequirementSet::~SimpleRequirementSet() { RemoveAllRequirements(); }

// Linux XP2 RVA 0x2336720
bool SimpleRequirementSet::Initialize(const RequirementSetParameters& parameters) {
    m_Definition = parameters.Definition;
    m_Context = parameters.Context;
    m_Subject = parameters.Subject;

    const auto& names = m_Definition->GetRequirements();
    m_Requirements.reserve(names.size());
    m_RequirementHandles.reserve(names.size());

    auto& requirementSystem = parameters.GameEffects.GetRequirementSystem();
    for (const auto& name : names) {
        auto requirement = requirementSystem.GetRequirement(m_Context, m_Subject, name);
        if (requirement) {
            m_Requirements.push_back(requirement);
        } else {
            requirement = requirementSystem.GetRequirement(m_Context, m_Subject, "NEVER_MET");
            if (requirement) {
                m_Requirements.push_back(requirement);
            }
        }
    }

    SimpleRequirementSet::Attach();
    SetState(Test(), false);
    return true;
}

// Linux XP2 RVA 0x2336eb0
void SimpleRequirementSet::Attach() {
    m_RequirementHandles.clear();
    for (const auto& requirement : m_Requirements) {
        auto handle = requirement->GetOnStateChanged().Subscribe(
        // Linux XP2 RVA 0x23f9990
            [this](const IRequirement*, RequirementState, RequirementState state) {
                RequirementChangedState(state);
            });
        m_RequirementHandles.push_back(std::move(handle));
    }
}

// Linux XP2 RVA 0x2337080
void SimpleRequirementSet::Detach() {
    if (m_RequirementHandles.size() > 0) {
        for (std::size_t i = 0; i < m_Requirements.size(); ++i) {
            m_Requirements[i]->GetOnStateChanged().Unsubscribe(m_RequirementHandles[i]);
        }
    }
}

} // namespace GameEffects::RequirementSets

// Linux XP2 RVA 0x2337100
int GameEffects::RequirementSets::SimpleRequirementSet::GetInstanceId() const { return m_Id; }

// Linux XP2 RVA 0x2337110
void GameEffects::RequirementSets::SimpleRequirementSet::SetInstanceId(int value) { this->m_Id = value; }

// Linux XP2 RVA 0x2337120
const GameEffects::RequirementSetDefinitionReference & GameEffects::RequirementSets::SimpleRequirementSet::GetDefinition() const { return m_Definition; }

// Linux XP2 RVA 0x2337130
const GameEffects::ModifierObjectReference & GameEffects::RequirementSets::SimpleRequirementSet::GetContext() const { return m_Context; }

// Linux XP2 RVA 0x2337140
const GameEffects::ModifierObjectReference & GameEffects::RequirementSets::SimpleRequirementSet::GetSubject() const { return m_Subject; }

// Linux XP2 RVA 0x2337150
GameEffects::RequirementState GameEffects::RequirementSets::SimpleRequirementSet::GetState() { return m_State; }

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2337160
bool SimpleRequirementSet::IsMet() const {
    return m_State == RequirementState::Met || m_State == RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x2337170
bool SimpleRequirementSet::GetProgress(int &, int &) const { return false; }

// Linux XP2 RVA 0x2337180
bool SimpleRequirementSet::IsTriggered() const { return m_State == RequirementState::MetOnce; }

// Linux XP2 RVA 0x2337190
void SimpleRequirementSet::ResetTrigger() {
    if (m_State == RequirementState::MetOnce) {
        m_State = RequirementState::Met;
    }
}

} // namespace GameEffects::RequirementSets

// Linux XP2 RVA 0x23371a0
GameEffects::IRequirementSet::OnStateChangedEvent & GameEffects::RequirementSets::SimpleRequirementSet::GetOnStateChanged() { return m_OnStateChanged; }

// Linux XP2 RVA 0x23371b0
const GameEffects::RequirementReferenceList & GameEffects::RequirementSets::SimpleRequirementSet::GetRequirements() const { return m_Requirements; }

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x23371c0
bool SimpleRequirementSet::Has(RequirementReference requirement) const {
    const auto found = std::find_if(m_Requirements.begin(), m_Requirements.end(),
        // Linux XP2 RVA 0x23f99a0
        [&requirement](const RequirementReference& candidate) {
            const auto* expected = requirement.get();
            return candidate.get() == expected;
        });
    return found != m_Requirements.end();
}

// Linux XP2 RVA 0x2337210
bool SimpleRequirementSet::References(const ModifierObjectReference& object) const {
    if (!object) {
        return false;
    }
    if (m_Context && m_Context->GetInstanceId() == object->GetInstanceId()) {
        return true;
    }
    if (m_Subject && m_Subject->GetInstanceId() == object->GetInstanceId()) {
        return true;
    }
    for (const auto& requirement : m_Requirements) {
        if (requirement->References(object)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23372b0
const std::string& SimpleRequirementSet::ToString() const {
    if (m_String.empty()) {
        std::stringstream text;
        text << GetInstanceId() << ":" << SimpleRequirementSet::GetDefinition()->GetId();
        m_String = text.str();
    }
    return m_String;
}

// Linux XP2 RVA 0x23374e0
void SimpleRequirementSet::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x23374f0
void SimpleRequirementSet::OnStateInvalid() { SetState(Test(), true); }

// Linux XP2 RVA 0x2337510
void SimpleRequirementSet::RequirementChangedState(RequirementState inner_state) {
    const auto old = m_State;
    const auto tested = Test();
    if (tested != RequirementState::NotMet && tested != RequirementState::NeverMet && inner_state == RequirementState::MetOnce) {
        const auto keep_alive = shared_from_this();
        SetState(RequirementState::MetOnce, false);
        m_OnStateChanged.Dispatch(this, old, m_State);
        SimpleRequirementSet::ResetTrigger();
    } else {
        SetState(tested, true);
    }
}

// Linux XP2 RVA 0x2336530
void SimpleRequirementSet::RemoveAllRequirements() {
    auto members = std::move(m_Requirements);
    auto handles = std::move(m_RequirementHandles);
    if (handles.size() > 0) {
        for (std::size_t i = 0; i < members.size(); ++i)
            members[i]->GetOnStateChanged().Unsubscribe(handles[i]);
    }
    handles.clear();
    members.clear();
}

// Linux XP2 RVA 0x23375b0
void SimpleRequirementSet::RemoveRequirement(const RequirementReference& requirement) {
    const auto found = std::find(m_Requirements.begin(), m_Requirements.end(), requirement);
    if (found == m_Requirements.end()) {
        return;
    }

    if (m_RequirementHandles.size() > 0) {
        const auto index = static_cast<std::size_t>(found - m_Requirements.begin());
        requirement->GetOnStateChanged().Unsubscribe(m_RequirementHandles[index]);
        m_RequirementHandles[index] = std::move(m_RequirementHandles.back());
        m_RequirementHandles.pop_back();
    }
    *found = std::move(m_Requirements.back());
    m_Requirements.pop_back();
}

void SimpleRequirementSet::SetState(RequirementState state, bool bDispatchIfChanged) {
    const auto old = std::exchange(m_State, state);
    if (m_State != old && bDispatchIfChanged) {
        const auto keep_alive = shared_from_this();
        m_OnStateChanged.Dispatch(this, old, m_State);
    }
}

} // namespace GameEffects::RequirementSets
