#pragma once
#include "GameCore/Definition/Government_XP2.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Government_XP2::GetTypeHash() const {
    return m_GovernmentTypeHash;
}
inline void GameCore::Definition::Government_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Government_XP2::SetFavor(int32 favor) {
    this->m_Favor = favor;
}
inline void GameCore::Definition::Government_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Government_XP2::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Government_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Government_XP2::~Government_XP2() = default;
}
