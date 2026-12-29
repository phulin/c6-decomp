#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasTerrain.h"
namespace GameCore::Definition {
inline const char * StartBiasTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasTerrains";
}
}
namespace GameCore::Definition {
inline const char * StartBiasTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TerrainType, Tier FROM StartBiasTerrains ORDER BY rowid";
}
}
