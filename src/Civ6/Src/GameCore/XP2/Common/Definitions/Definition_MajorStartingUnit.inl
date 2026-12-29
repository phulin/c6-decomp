#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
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
