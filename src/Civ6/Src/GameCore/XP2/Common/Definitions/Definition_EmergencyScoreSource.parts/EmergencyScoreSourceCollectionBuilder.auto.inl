#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
namespace GameCore::Definition {
inline const char * EmergencyScoreSourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyScoreSources";
}
}
namespace GameCore::Definition {
inline const char * EmergencyScoreSourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackedEnemyCity, Description, EmergencyType, FromAtWar, FromBadCO2Footprint, "
           "FromBuilding, FromCO2Footprint, FromDistrict, FromFavor, FromGold, FromGreatPerson, FromProject, "
           "FromSacrificedUnitStrength, KilledEnemyUnit, MilitaryInEnemyTerritory, ReligionAttackedEnemy, "
           "ReligiousInEnemyTerritory, ReligiousUnitsInEnemyTerritory, ScoreAmount, ScoreSourceType, "
           "SpreadReligion FROM EmergencyScoreSources ORDER BY rowid";
}
}
