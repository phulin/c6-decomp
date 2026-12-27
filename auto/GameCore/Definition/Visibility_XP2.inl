#pragma once
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Visibility_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Visibility_XP2::SetIsEspionageViewAll(bool espionageViewAll) {
    this->m_EspionageViewAll = espionageViewAll;
}
inline void GameCore::Definition::Visibility_XP2::SetIsEspionageViewCapital(bool espionageViewCapital) {
    this->m_EspionageViewCapital = espionageViewCapital;
}
inline void GameCore::Definition::Visibility_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Visibility_XP2::GetTypeHash() const {
    return m_VisibilityTypeHash;
}
namespace GameCore::Definition {
inline void Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Visibility_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Visibility_XP2::~Visibility_XP2() = default;
}
