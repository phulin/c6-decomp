#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/SimpleRequirement.cpp.h"

#include <sstream>

// Linux XP2 RVA 0x233aba0
void GameEffects::Requirements::SimpleRequirement::Deactivate() {
    this->m_IsActive = false;
}

// Linux XP2 RVA 0x233abc0
int GameEffects::Requirements::SimpleRequirement::GetInstanceId() const {
    return m_Id;
}

// Linux XP2 RVA 0x233abd0
void GameEffects::Requirements::SimpleRequirement::SetInstanceId(int id) {
    this->m_Id = id;
}

// Linux XP2 RVA 0x233ad20
void GameEffects::Requirements::SimpleRequirement::Activate() {
    this->m_IsActive = true;
}

// Linux XP2 RVA 0x233ade0
bool GameEffects::Requirements::SimpleRequirement::IsActive() const {
    return m_IsActive;
}

// Linux XP2 RVA 0x233adf0
bool GameEffects::Requirements::SimpleRequirement::IsEphemeral() const {
    return false;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233ae30
const std::string& SimpleRequirement::ToString() const {
    if (m_String.empty()) {
        std::stringstream text;
        text << GetInstanceId() << ":" << SimpleRequirement::GetDefinition()->GetId();
        m_String = text.str();
    }
    return m_String;
}

// Linux XP2 RVA 0x233a290
void SimpleRequirement::Invalidate() { SetState(true); }

// Linux XP2 RVA 0x233adc0
bool SimpleRequirement::GetProgress(int & current, int & total) const {
    total = 1;
    current = SimpleRequirement::IsMet();
    return true;
}

// Linux XP2 RVA 0x233b120
GameEffects::RequirementState SimpleRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::Met: return GameEffects::RequirementState::NotMet;
    case GameEffects::RequirementState::MetOnce: return GameEffects::RequirementState::NotMet;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

// Linux XP2 RVA 0x233b140
bool SimpleRequirement::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x233aae0
SimpleRequirement::SimpleRequirement()
    : m_Id(-1), m_IsActive(false), m_OnStateChanged(), m_State(RequirementState::NotMet) {}

// Linux XP2 RVA 0x233abb0
// Linux XP2 RVA 0x23f8ad0
SimpleRequirement::~SimpleRequirement() {
    Deactivate();
}

// Linux XP2 RVA 0x233abe0
bool SimpleRequirement::Initialize(const RequirementParameters& parameters) {
    m_Definition = parameters.Definition;
    m_Context = parameters.Context;
    m_Subject = parameters.Subject;
    if (!OnInitialize(parameters)) return false;
    SimpleRequirement::Activate();
    if (m_Definition->IsTriggered())
        SimpleRequirement::ForceState(RequirementState::NotMet);
    else
        SetState(false);
    return true;
}

// Linux XP2 RVA 0x233ad80
const RequirementDefinitionReference& SimpleRequirement::GetDefinition() const {
    return m_Definition;
}

// Linux XP2 RVA 0x233ad90
const ModifierObjectReference& SimpleRequirement::GetContext() const {
    return m_Context;
}

// Linux XP2 RVA 0x2339b70
const ModifierObjectReference& SimpleRequirement::GetSubject() const {
    return m_Subject;
}

// Linux XP2 RVA 0x233ae00
IRequirement::OnStateChangedEvent& SimpleRequirement::GetOnStateChanged() {
    return m_OnStateChanged;
}

// Linux XP2 RVA 0x233ada0
RequirementState SimpleRequirement::GetState() {
    return m_State;
}

// Linux XP2 RVA 0x233ad30
void SimpleRequirement::ForceState(RequirementState state) {
    m_State = state;
}

// Linux XP2 RVA 0x233adb0
bool SimpleRequirement::IsMet() const {
    return m_State == RequirementState::Met || m_State == RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x233ae10
RequirementReferenceList SimpleRequirement::GetInnerRequirements() const {
    return RequirementReferenceList(0);
}

// Linux XP2 RVA 0x233ae20
RequirementSetReferenceList SimpleRequirement::GetInnerRequirementSets() const {
    return RequirementSetReferenceList(0);
}

// Linux XP2 RVA 0x23396e0
bool SimpleRequirement::References(const ModifierObjectReference& object) const {
    if (!object) return false;
    if (m_Context && m_Context->GetInstanceId() == object->GetInstanceId()) return true;
    if (m_Subject && m_Subject->GetInstanceId() == object->GetInstanceId()) return true;
    const auto innerRequirements = GetInnerRequirements();
    for (const auto& inner : innerRequirements) {
        if (inner->References(object)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x233b050
void SimpleRequirement::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x233ad40
void SimpleRequirement::SetState(bool dispatchIfChanged) {
    if (m_IsActive) SetState(Test(), dispatchIfChanged);
}

// Linux XP2 RVA 0x233b060
void SimpleRequirement::SetState(RequirementState state, bool dispatchIfChanged) {
    if (!m_IsActive) return;
    const auto previous = m_State;
    m_State = m_Definition->IsInverse() ? Inverse(state) : state;
    if (m_Definition->IsTriggered() && m_State == RequirementState::Met)
        m_State = RequirementState::MetOnce;
    if (dispatchIfChanged && (previous != m_State || m_State == RequirementState::MetOnce)) {
        const auto keepAlive = shared_from_this();
        m_OnStateChanged.Dispatch(this, previous, m_State);
    }
}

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

template IUnitInterface* SimpleRequirement::CascadeQueryInterface<IUnitInterface>();
template IPlayerInterface* SimpleRequirement::CascadeQueryInterface<IPlayerInterface>();

} // namespace GameEffects::Requirements
