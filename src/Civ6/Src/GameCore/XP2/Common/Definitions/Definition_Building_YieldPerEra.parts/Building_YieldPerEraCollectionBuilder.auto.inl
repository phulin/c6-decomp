#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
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
