#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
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
