#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
namespace GameCore::Definition {
inline const char * StartBiasRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasRivers";
}
}
namespace GameCore::Definition {
inline const char * StartBiasRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, Tier FROM StartBiasRivers ORDER BY rowid";
}
}
