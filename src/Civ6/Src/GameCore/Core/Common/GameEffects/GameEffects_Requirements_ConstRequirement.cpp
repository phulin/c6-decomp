#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_ConstRequirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include <sstream>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a400
ConstRequirement::ConstRequirement()
    : m_Id(-1), m_OnStateChanged(), m_State(RequirementState::NotMet) {}

// Linux XP2 RVA 0x233a4c0
bool ConstRequirement::Initialize(const RequirementParameters& parameters) {
    m_Definition = parameters.Definition;
    m_Context = parameters.Context;
    m_Subject = parameters.Subject;
    return OnInitialize(parameters);
}

} // namespace GameEffects::Requirements

// Linux XP2 RVA 0x233a5c0
int GameEffects::Requirements::ConstRequirement::GetInstanceId() const {
    return m_Id;
}

// Linux XP2 RVA 0x233a5d0
void GameEffects::Requirements::ConstRequirement::SetInstanceId(int id) {
    this->m_Id = id;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a5e0
const RequirementDefinitionReference& ConstRequirement::GetDefinition() const {
    return m_Definition;
}

// Linux XP2 RVA 0x233a5f0
const ModifierObjectReference& ConstRequirement::GetContext() const {
    return m_Context;
}

// Linux XP2 RVA 0x233a600
const ModifierObjectReference& ConstRequirement::GetSubject() const {
    return m_Subject;
}

// Linux XP2 RVA 0x233a610
RequirementState ConstRequirement::GetState() {
    return m_State;
}

// Linux XP2 RVA 0x233a620
void ConstRequirement::ForceState(RequirementState state) {
    m_State = state;
}

// Linux XP2 RVA 0x233a630
bool ConstRequirement::IsMet() const {
    return m_State == RequirementState::Met || m_State == RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x233a640
bool ConstRequirement::GetProgress(int & current, int & total) const {
    total = ConstRequirement::IsMet() ? 1 : 0;
    current = ConstRequirement::IsMet() ? 1 : 0;
    return true;
}

} // namespace GameEffects::Requirements

// Linux XP2 RVA 0x233a670
void GameEffects::Requirements::ConstRequirement::Activate() {
}

// Linux XP2 RVA 0x233a680
void GameEffects::Requirements::ConstRequirement::Deactivate() {
}

// Linux XP2 RVA 0x233a690
bool GameEffects::Requirements::ConstRequirement::IsActive() const {
    return false;
}

// Linux XP2 RVA 0x233a6a0
bool GameEffects::Requirements::ConstRequirement::IsEphemeral() const {
    return false;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a6b0
IRequirement::OnStateChangedEvent& ConstRequirement::GetOnStateChanged() {
    return m_OnStateChanged;
}

// Linux XP2 RVA 0x233a6c0
RequirementReferenceList ConstRequirement::GetInnerRequirements() const {
    return RequirementReferenceList(0);
}

// Linux XP2 RVA 0x233a6d0
RequirementSetReferenceList ConstRequirement::GetInnerRequirementSets() const {
    return RequirementSetReferenceList(0);
}

// Linux XP2 RVA 0x233a6e0
bool ConstRequirement::References(const ModifierObjectReference& object) const {
    if (!object) return false;
    if (m_Context && m_Context->GetInstanceId() == object->GetInstanceId()) return true;
    if (m_Subject && m_Subject->GetInstanceId() == object->GetInstanceId()) return true;
    const auto inner_requirements = ConstRequirement::GetInnerRequirements();
    for (const auto& req : inner_requirements) {
        if (req->References(object)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x233a7c0
const std::string& ConstRequirement::ToString() const {
    if (m_String.empty()) {
        std::stringstream text;
        text << GetInstanceId() << ":" << ConstRequirement::GetDefinition()->GetId();
        m_String = text.str();
    }
    return m_String;
}

// Linux XP2 RVA 0x233a9e0
void ConstRequirement::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x233a9f0
GameEffects::RequirementState ConstRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::Met: return GameEffects::RequirementState::NotMet;
    case GameEffects::RequirementState::MetOnce: return GameEffects::RequirementState::NotMet;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

// Linux XP2 RVA 0x233aa10
bool ConstRequirement::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x2338cd0
void ConstRequirement::SetState(RequirementState state) {
    m_State = m_Definition->IsInverse() ? Inverse(state) : state;
}

} // namespace GameEffects::Requirements
