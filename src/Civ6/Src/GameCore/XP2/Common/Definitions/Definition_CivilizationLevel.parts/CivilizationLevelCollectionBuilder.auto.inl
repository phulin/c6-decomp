#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
namespace GameCore::Definition {
inline const char * CivilizationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLevels";
}
}
namespace GameCore::Definition {
inline const char * CivilizationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CanAnnexTilesWithCulture, CanAnnexTilesWithGold, CanAnnexTilesWithReceivedInfluence, "
           "CanBuildWonders, CanEarnGreatPeople, CanFoundCities, CanGiveInfluence, CanReceiveInfluence, "
           "CivilizationLevelType, IgnoresUnitStrategicResourceRequirements, StartingTilesForCity FROM "
           "CivilizationLevels ORDER BY rowid";
}
}
