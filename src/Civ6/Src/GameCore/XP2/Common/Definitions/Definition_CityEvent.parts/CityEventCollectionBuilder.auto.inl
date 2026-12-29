#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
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
