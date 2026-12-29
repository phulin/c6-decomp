#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasResources";
}
}
namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, ResourceType, Tier FROM StartBiasResources ORDER BY rowid";
}
}
