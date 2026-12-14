#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f65b0
void EmergencyBuff::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6610
void EmergencyBuff::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6650
void EmergencyBuff::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
    m_ModifierIDHash = modifierID ? GameCore::Utilities::MakeHash(modifierID) : 0;
}

// Linux XP2 RVA 0x2231980
EmergencyBuff::EmergencyBuff() = default;

// Linux XP2 RVA 0x227b530
// Linux XP2 RVA 0x227b570
EmergencyBuff::~EmergencyBuff() = default;

// Linux XP2 RVA 0x231bc20
void EmergencyBuff::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x272e920
const char* EmergencyBuff::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
