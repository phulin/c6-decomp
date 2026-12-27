#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyReward.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyReward.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}









} // namespace GameCore::Definition
