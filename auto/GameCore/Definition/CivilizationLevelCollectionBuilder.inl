#pragma once
#include "GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"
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
