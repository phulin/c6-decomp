#pragma once
#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CityEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityEvents";
}
}
namespace GameCore::Definition {
inline const char * CityEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM CityEvents ORDER BY rowid";
}
}
