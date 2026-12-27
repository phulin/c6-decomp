#pragma once
#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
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
