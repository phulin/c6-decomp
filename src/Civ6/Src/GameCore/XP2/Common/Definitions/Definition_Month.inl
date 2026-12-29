#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Month::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Month::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Month::GetTypeHash() const {
    return m_MonthTypeHash;
}
namespace GameCore::Definition {
inline void Month::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Month::SetMonthType(const char * monthType) {
    if (monthType) {
        m_MonthType = monthType;
        m_MonthTypeHash = GameCore::Utilities::MakeHash(monthType);
    } else {
        m_MonthType.Empty();
        m_MonthTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Month::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * MonthCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Months";
}
}
namespace GameCore::Definition {
inline const char * MonthCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, MonthType FROM Months ORDER BY rowid";
}
}
