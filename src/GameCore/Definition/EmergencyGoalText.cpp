#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyGoalText.cpp.h"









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



// Linux XP2 RVA 0x231bc80
const char * EmergencyGoalText::GetTypeName() const {
    return m_GoalType.c_str();
}















} // namespace GameCore::Definition
