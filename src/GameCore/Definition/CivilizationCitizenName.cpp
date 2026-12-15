#include "GameCore/Definition/CivilizationCitizenName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efc90
void CivilizationCitizenName::SetCitizenName(const char* citizenName) {
    m_CitizenName = citizenName ? citizenName : "";
}

// Linux XP2 RVA 0x21efcb0
void CivilizationCitizenName::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x222a420
CivilizationCitizenName::CivilizationCitizenName() = default;

// Linux XP2 RVA 0x2279fb0
// Linux XP2 RVA 0x2279fe0
CivilizationCitizenName::~CivilizationCitizenName() = default;

// Linux XP2 RVA 0x231b390
void CivilizationCitizenName::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22897a0
    [[nodiscard]] std::int32_t CivilizationCitizenName::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222a480
    void CivilizationCitizenName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b7d00
    void CivilizationCitizenName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222a490
    void CivilizationCitizenName::SetIsFemale(bool female) { m_Female = female; }

    // Linux XP2 RVA 0x222a4a0
    void CivilizationCitizenName::SetIsModern(bool modern) { m_Modern = modern; }

    // Linux XP2 RVA 0x29b3710
    [[nodiscard]] const char* CivilizationCitizenName::GetCitizenName() const { return m_CitizenName.c_str(); }

    // Linux XP2 RVA 0x2b557c0
    [[nodiscard]] bool CivilizationCitizenName::IsFemale() const { return m_Female; }

    // Linux XP2 RVA 0x2b557d0
    [[nodiscard]] bool CivilizationCitizenName::IsModern() const { return m_Modern; }

}
