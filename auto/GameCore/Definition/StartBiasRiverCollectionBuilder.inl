#pragma once
#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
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
