#pragma once
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * MajorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MajorStartingUnits";
}
}
namespace GameCore::Definition {
inline const char * MajorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiOnly, DifficultyDelta, District, Era, MinDifficulty, NotStartTile, "
           "OnDistrictCreated, Quantity, Unit FROM MajorStartingUnits ORDER BY rowid";
}
}
