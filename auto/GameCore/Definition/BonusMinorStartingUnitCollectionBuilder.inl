#pragma once
#include "GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"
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
