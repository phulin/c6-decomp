#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f67a0
void EmergencyGoalText::SetGoalDescription(const char* goalDescription) {
    if (goalDescription) m_GoalDescription = goalDescription;
    else m_GoalDescription.reset();
}

// Linux XP2 RVA 0x21f6800
void EmergencyGoalText::SetGoalType(const char* goalType) {
    m_GoalType = goalType ? goalType : "";
    m_GoalTypeHash = goalType ? c6::initialization::MakeHash(goalType) : 0;
}

// Linux XP2 RVA 0x21f6840
void EmergencyGoalText::SetListGoal(const char* listGoal) {
    if (listGoal) m_ListGoal = listGoal;
    else m_ListGoal.reset();
}

// Linux XP2 RVA 0x21f68a0
void EmergencyGoalText::SetShortGoalDescription(const char* shortGoalDescription) {
    if (shortGoalDescription) m_ShortGoalDescription = shortGoalDescription;
    else m_ShortGoalDescription.reset();
}

// Linux XP2 RVA 0x21f6900
void EmergencyGoalText::SetShortTargetGoalDescription(const char* shortTargetGoalDescription) {
    if (shortTargetGoalDescription) m_ShortTargetGoalDescription = shortTargetGoalDescription;
    else m_ShortTargetGoalDescription.reset();
}

// Linux XP2 RVA 0x21f6960
void EmergencyGoalText::SetTargetListGoal(const char* targetListGoal) {
    if (targetListGoal) m_TargetListGoal = targetListGoal;
    else m_TargetListGoal.reset();
}

// Linux XP2 RVA 0x21f69c0
void EmergencyGoalText::SetTentativeGoalDescription(const char* tentativeGoalDescription) {
    if (tentativeGoalDescription) m_TentativeGoalDescription = tentativeGoalDescription;
    else m_TentativeGoalDescription.reset();
}

// Linux XP2 RVA 0x2231b10
EmergencyGoalText::EmergencyGoalText() = default;

// Linux XP2 RVA 0x227b590
// Linux XP2 RVA 0x227b5f0
EmergencyGoalText::~EmergencyGoalText() = default;

// XP2 pending 0x231bc50
void EmergencyGoalText::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bc50: push   r14
    0x231bc52: push   rbx
    0x231bc53: push   rax
    0x231bc54: mov    r14,rsi
    0x231bc57: mov    rbx,rdi
    0x231bc5a: call   1efefc0 <GameCore::Definition::EmergencyGoalText::GetTypeName() const@plt>
    0x231bc5f: mov    rdi,rbx
    0x231bc62: mov    rsi,r14
    0x231bc65: mov    rdx,rax
    0x231bc68: add    rsp,0x8
    0x231bc6c: pop    rbx
    0x231bc6d: pop    r14
    0x231bc6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bc50);
}

// Linux XP2 RVA 0x231bc80
const char* EmergencyGoalText::GetTypeName() const {
    return m_GoalType.c_str();
}

// Linux XP2 RVA 0x272eab0
const char* EmergencyGoalText::GetGoalDescription() const {
    return m_GoalDescription ? m_GoalDescription->c_str() : nullptr;
}

// Linux XP2 RVA 0x272eae0
const char* EmergencyGoalText::GetTentativeGoalDescription() const {
    return m_TentativeGoalDescription ? m_TentativeGoalDescription->c_str() : nullptr;
}

// Linux XP2 RVA 0x272eb10
const char* EmergencyGoalText::GetShortGoalDescription() const {
    return m_ShortGoalDescription ? m_ShortGoalDescription->c_str() : nullptr;
}

// Linux XP2 RVA 0x272eb40
const char* EmergencyGoalText::GetShortTargetGoalDescription() const {
    return m_ShortTargetGoalDescription ? m_ShortTargetGoalDescription->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec80
const char* EmergencyGoalText::GetListGoal() const {
    return m_ListGoal ? m_ListGoal->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ecb0
const char* EmergencyGoalText::GetTargetListGoal() const {
    return m_TargetListGoal ? m_TargetListGoal->c_str() : nullptr;
}

} // namespace GameCore::Definition
