#pragma once
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool female) {
    this->m_Female = female;
}
inline void GameCore::Definition::CivilizationCitizenName::SetIsModern(bool modern) {
    this->m_Modern = modern;
}
inline int32 GameCore::Definition::CivilizationCitizenName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivilizationCitizenName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    if (citizenName) {
        m_CitizenName = citizenName;
    } else {
        m_CitizenName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * CivilizationCitizenName::GetCitizenName() const { return m_CitizenName.c_str(); }
}
namespace GameCore::Definition {
inline CivilizationCitizenName::~CivilizationCitizenName() = default;
}
