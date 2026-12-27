#pragma once
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GoodyHutCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHuts";
}
}
namespace GameCore::Definition {
inline const char * GoodyHutCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoodyHutType, ImprovementType, ShowMoment, Weight FROM GoodyHuts ORDER BY rowid";
}
}
