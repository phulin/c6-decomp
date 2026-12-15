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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228fd70
    [[nodiscard]] std::int32_t EmergencyBuff::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2231a00
    void EmergencyBuff::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c65e0
    void EmergencyBuff::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2290c30
    void EmergencyBuff::SetEmergencyRef(const EmergencyAlliance* emergencyRef) { m_EmergencyRef = emergencyRef; }

    // Linux XP2 RVA 0x2939100
    [[nodiscard]] const char* EmergencyBuff::GetModifierID() const { return m_ModifierID.c_str(); }

    // Linux XP2 RVA 0x2939130
    [[nodiscard]] std::uint32_t EmergencyBuff::GetModifierIDHash() const { return m_ModifierIDHash; }

}
