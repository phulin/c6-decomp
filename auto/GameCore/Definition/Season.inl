#pragma once
#include "GameCore/Definition/Season.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Season::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Season::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Season::GetTypeHash() const {
    return m_SeasonTypeHash;
}
namespace GameCore::Definition {
inline void Season::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Season::SetSeasonType(const char * seasonType) {
    if (seasonType) {
        m_SeasonType = seasonType;
        m_SeasonTypeHash = GameCore::Utilities::MakeHash(seasonType);
    } else {
        m_SeasonType.Empty();
        m_SeasonTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Season::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Season::~Season() = default;
}
