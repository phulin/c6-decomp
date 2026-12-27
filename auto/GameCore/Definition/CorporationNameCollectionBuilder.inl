#pragma once
#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CorporationNames";
}
}
namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ID, NameType, TextKey FROM CorporationNames ORDER BY rowid";
}
}
