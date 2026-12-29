#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
namespace GameCore::Definition {
inline const char * DealItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DealItems";
}
}
namespace GameCore::Definition {
inline const char * DealItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDurationTrade, DealItemType, Description, Name FROM DealItems ORDER BY rowid";
}
}
