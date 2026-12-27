#pragma once
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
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
