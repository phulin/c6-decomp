#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char* emergencyText) {
    m_EmergencyText = emergencyText ? emergencyText : "";
    m_EmergencyTextHash = emergencyText ? GameCore::Utilities::MakeHash(emergencyText) : 0;
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char* goalText) {
    m_GoalText = goalText ? goalText : "";
    m_GoalTextHash = goalText ? GameCore::Utilities::MakeHash(goalText) : 0;
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char* goalTrigger) {
    m_GoalTrigger = goalTrigger ? goalTrigger : "";
    m_GoalTriggerHash = goalTrigger ? GameCore::Utilities::MakeHash(goalTrigger) : 0;
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char* memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5eb0
void EmergencyAlliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char* targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char* trigger) {
    m_Trigger = trigger ? trigger : "";
    m_TriggerHash = trigger ? GameCore::Utilities::MakeHash(trigger) : 0;
}

// Linux XP2 RVA 0x2230ed0
EmergencyAlliance::EmergencyAlliance() = default;

// Linux XP2 RVA 0x227b340
// Linux XP2 RVA 0x227b3c0
EmergencyAlliance::~EmergencyAlliance() = default;

// Linux XP2 RVA 0x231bb80
void EmergencyAlliance::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
