#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
    m_ModifierIDHash = modifierID ? GameCore::Utilities::MakeHash(modifierID) : 0;
}

// Linux XP2 RVA 0x2231c20
EmergencyReward::EmergencyReward() = default;

// Linux XP2 RVA 0x227b610
// Linux XP2 RVA 0x227b650
EmergencyReward::~EmergencyReward() = default;

// Linux XP2 RVA 0x231bcb0
void EmergencyReward::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x272e980
const char* EmergencyReward::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
