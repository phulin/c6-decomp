#pragma once
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaStrategics";
}
}
namespace GameCore::Definition {
inline const char * Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaStrategics "
           "ORDER BY rowid";
}
}
