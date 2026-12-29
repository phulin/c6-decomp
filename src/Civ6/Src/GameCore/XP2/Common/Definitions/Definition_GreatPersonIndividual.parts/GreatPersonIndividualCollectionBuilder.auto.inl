#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
namespace GameCore::Definition {
inline const char * GreatPersonIndividualCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonIndividuals";
}
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividualCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, ActionEffectTextOverride, ActionEffectTileHighlighting, "
           "ActionNameTextOverride, ActionRequiresAdjacentBarbarianUnit, ActionRequiresAdjacentMountain, "
           "ActionRequiresAdjacentOwnedTile, ActionRequiresCityGreatWorkObjectType, "
           "ActionRequiresCityStateTerritory, ActionRequiresCompletedDistrictType, "
           "ActionRequiresEnemyMilitaryUnitWithinXTiles, ActionRequiresEnemyTerritory, ActionRequiresGoldCost, "
           "ActionRequiresIncompleteSpaceRaceProject, ActionRequiresIncompleteWonder, "
           "ActionRequiresLandMilitaryUnitWithinXTiles, ActionRequiresMilitaryUnitDomain, "
           "ActionRequiresMissingBuildingType, ActionRequiresNearbyUnitWithTagA, "
           "ActionRequiresNearbyUnitWithTagB, ActionRequiresNoMilitaryUnit, ActionRequiresNonHostileTerritory, "
           "ActionRequiresOnOrAdjacentFeatureType, ActionRequiresOnOrAdjacentNaturalWonder, "
           "ActionRequiresOwnedTile, ActionRequiresPlayerRelicSlot, ActionRequiresSuzerainTerritory, "
           "ActionRequiresUnitCanGainExperience, ActionRequiresUnitMilitaryFormation, ActionRequiresUnownedTile,"
           " ActionRequiresVisibleLuxury, AreaHighlightRadius, BirthEffectTextOverride, BirthNameTextOverride, "
           "EraType, Gender, GreatPersonClassType, GreatPersonIndividualType, Name FROM GreatPersonIndividuals "
           "ORDER BY rowid";
}
}
