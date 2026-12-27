#pragma once
#include "GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_YieldPerEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldsPerEra";
}
}
namespace GameCore::Definition {
inline const char * Building_YieldPerEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldsPerEra ORDER BY rowid";
}
}
