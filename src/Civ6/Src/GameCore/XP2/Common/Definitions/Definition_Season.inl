#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Season.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
}

namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Seasons";
}
}
namespace GameCore::Definition {
inline const char * SeasonCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, SeasonType FROM Seasons ORDER BY rowid";
}
}
