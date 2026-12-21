#include "String/BasicT.inl"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x222a480
void GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222a490
void GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool female) {
    this->m_Female = female;
}

// Linux XP2 RVA 0x222a4a0
void GameCore::Definition::CivilizationCitizenName::SetIsModern(bool modern) {
    this->m_Modern = modern;
}

// Linux XP2 RVA 0x22897a0
int32 GameCore::Definition::CivilizationCitizenName::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b7d00
void GameCore::Definition::CivilizationCitizenName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b557c0
bool GameCore::Definition::CivilizationCitizenName::IsFemale() const {
    return m_Female;
}

// Linux XP2 RVA 0x2b557d0
bool GameCore::Definition::CivilizationCitizenName::IsModern() const {
    return m_Modern;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efc90
void CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    if (citizenName) {
        m_CitizenName = citizenName;
    } else {
        m_CitizenName.Empty();
    }
}

// Linux XP2 RVA 0x21efcb0
void CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x231b390
void CivilizationCitizenName::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x29b3710
const char * CivilizationCitizenName::GetCitizenName() const { return m_CitizenName.c_str(); }

// Linux XP2 RVA 0x222a420
CivilizationCitizenName::CivilizationCitizenName() = default;

// Linux XP2 RVA 0x2279fb0
// Linux XP2 RVA 0x2279fe0
CivilizationCitizenName::~CivilizationCitizenName() = default;

} // namespace GameCore::Definition
