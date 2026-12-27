#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/EmergencyAlliance.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyAlliance.cpp.h"



































namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
    if (emergencyText) {
        m_EmergencyText = emergencyText;
        m_EmergencyTextHash = GameCore::Utilities::MakeHash(emergencyText);
    } else {
        m_EmergencyText.Empty();
        m_EmergencyTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char * goalText) {
    if (goalText) {
        m_GoalText = goalText;
        m_GoalTextHash = GameCore::Utilities::MakeHash(goalText);
    } else {
        m_GoalText.Empty();
        m_GoalTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
    if (goalTrigger) {
        m_GoalTrigger = goalTrigger;
        m_GoalTriggerHash = GameCore::Utilities::MakeHash(goalTrigger);
    } else {
        m_GoalTrigger.Empty();
        m_GoalTriggerHash = 0;
    }
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.Clear();
}



// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char * trigger) {
    if (trigger) {
        m_Trigger = trigger;
        m_TriggerHash = GameCore::Utilities::MakeHash(trigger);
    } else {
        m_Trigger.Empty();
        m_TriggerHash = 0;
    }
}

















// Linux XP2 RVA 0x227b340
// Linux XP2 RVA 0x227b3c0
EmergencyAlliance::~EmergencyAlliance() = default;





} // namespace GameCore::Definition
