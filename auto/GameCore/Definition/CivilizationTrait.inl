#pragma once
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CivilizationTrait::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}
inline uint32 GameCore::Definition::CivilizationTrait::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}
namespace GameCore::Definition {
inline void CivilizationTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * CivilizationTrait::GetTraitType() const {
    return m_TraitType.c_str();
}
}
namespace GameCore::Definition {
inline const char * CivilizationTrait::GetCivilizationType() const {
    return m_CivilizationType.c_str();
}
}
namespace GameCore::Definition {
inline CivilizationTrait::~CivilizationTrait() = default;
}
