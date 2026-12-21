#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2231a00
void GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228fd70
int32 GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c65e0
void GameCore::Definition::EmergencyBuff::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2939130
uint32 GameCore::Definition::EmergencyBuff::GetModifierIDHash() const {
    return m_ModifierIDHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f65b0
void EmergencyBuff::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f6610
void EmergencyBuff::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6650
void EmergencyBuff::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}

// Linux XP2 RVA 0x2290c30
void EmergencyBuff::SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef) { m_EmergencyRef = emergencyRef; }

// Linux XP2 RVA 0x231bc20
void EmergencyBuff::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x272e920
const char * EmergencyBuff::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2939100
const char * EmergencyBuff::GetModifierID() const { return m_ModifierID.c_str(); }

// Linux XP2 RVA 0x2231980
EmergencyBuff::EmergencyBuff() = default;

// Linux XP2 RVA 0x227b530
// Linux XP2 RVA 0x227b570
EmergencyBuff::~EmergencyBuff() = default;

} // namespace GameCore::Definition
