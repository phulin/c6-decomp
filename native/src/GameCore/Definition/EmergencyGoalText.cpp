#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2231c10
void GameCore::Definition::EmergencyGoalText::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2290150
int32 GameCore::Definition::EmergencyGoalText::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c6900
void GameCore::Definition::EmergencyGoalText::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c6e30
uint32 GameCore::Definition::EmergencyGoalText::GetTypeHash() const {
    return m_GoalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f67a0
void EmergencyGoalText::SetGoalDescription(const char * goalDescription) {
    if (goalDescription) m_GoalDescription = goalDescription;
    else m_GoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6800
void EmergencyGoalText::SetGoalType(const char * goalType) {
    if (goalType) {
        m_GoalType = goalType;
        m_GoalTypeHash = GameCore::Utilities::MakeHash(goalType);
    } else {
        m_GoalType.Empty();
        m_GoalTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6840
void EmergencyGoalText::SetListGoal(const char * listGoal) {
    if (listGoal) m_ListGoal = listGoal;
    else m_ListGoal.Clear();
}

// Linux XP2 RVA 0x21f68a0
void EmergencyGoalText::SetShortGoalDescription(const char * shortGoalDescription) {
    if (shortGoalDescription) m_ShortGoalDescription = shortGoalDescription;
    else m_ShortGoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6900
void EmergencyGoalText::SetShortTargetGoalDescription(const char * shortTargetGoalDescription) {
    if (shortTargetGoalDescription) m_ShortTargetGoalDescription = shortTargetGoalDescription;
    else m_ShortTargetGoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6960
void EmergencyGoalText::SetTargetListGoal(const char * targetListGoal) {
    if (targetListGoal) m_TargetListGoal = targetListGoal;
    else m_TargetListGoal.Clear();
}

// Linux XP2 RVA 0x21f69c0
void EmergencyGoalText::SetTentativeGoalDescription(const char * tentativeGoalDescription) {
    if (tentativeGoalDescription) m_TentativeGoalDescription = tentativeGoalDescription;
    else m_TentativeGoalDescription.Clear();
}

// Linux XP2 RVA 0x231bc50
void EmergencyGoalText::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bc80
const char * EmergencyGoalText::GetTypeName() const {
    return m_GoalType.c_str();
}

// Linux XP2 RVA 0x272eab0
const char * EmergencyGoalText::GetGoalDescription() const {
    return m_GoalDescription.IsValid() ? m_GoalDescription.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272eae0
const char * EmergencyGoalText::GetTentativeGoalDescription() const {
    return m_TentativeGoalDescription.IsValid() ? m_TentativeGoalDescription.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272eb10
const char * EmergencyGoalText::GetShortGoalDescription() const {
    return m_ShortGoalDescription.IsValid() ? m_ShortGoalDescription.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272eb40
const char * EmergencyGoalText::GetShortTargetGoalDescription() const {
    return m_ShortTargetGoalDescription.IsValid() ? m_ShortTargetGoalDescription.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec80
const char * EmergencyGoalText::GetListGoal() const {
    return m_ListGoal.IsValid() ? m_ListGoal.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ecb0
const char * EmergencyGoalText::GetTargetListGoal() const {
    return m_TargetListGoal.IsValid() ? m_TargetListGoal.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2231b10
EmergencyGoalText::EmergencyGoalText() = default;

// Linux XP2 RVA 0x227b590
// Linux XP2 RVA 0x227b5f0
EmergencyGoalText::~EmergencyGoalText() = default;

} // namespace GameCore::Definition
