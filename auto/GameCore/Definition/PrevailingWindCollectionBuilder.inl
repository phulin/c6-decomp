#pragma once
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * PrevailingWindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PrevailingWinds";
}
}
namespace GameCore::Definition {
inline const char * PrevailingWindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DirectionType, MaximumLatitude, MinimumLatitude, Weight FROM PrevailingWinds ORDER BY "
           "rowid";
}
}
