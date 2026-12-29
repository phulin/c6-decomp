#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
namespace GameCore::Definition {
inline const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BonusMinorStartingUnits";
}
}
namespace GameCore::Definition {
inline const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyDelta, District, Era, MinDifficulty, OnDistrictCreated, Quantity, Unit FROM "
           "BonusMinorStartingUnits ORDER BY rowid";
}
}
