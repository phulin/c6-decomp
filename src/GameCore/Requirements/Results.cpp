#include "GameCore/Requirements/Results.hpp"
#include "FixedPointT.inl"

namespace GameCore::Requirements {

// Linux XP2 RVA 0x1fe2a10
Results::Results()
    : MeetsRequirements(false), FullFailure(false), bInProgress(false),
      NeededBuilding(BuildingTypes::NO_BUILDING),
      NeededBuildingTheSecond(BuildingTypes::NO_BUILDING),
      NeededBuildingTheThird(BuildingTypes::NO_BUILDING),
      NeededMissingBuilding(BuildingTypes::NO_BUILDING), NeededCivic(CivicTypes::NO_CIVIC),
      NeededDistrict(DistrictTypes::NO_DISTRICT),
      NeededAdjacentDistrict(DistrictTypes::NO_DISTRICT), NeededPopulation(0),
      NeededTech(TechTypes::NO_TECH), AlreadyExists(false), IsOccupied(false),
      DistrictIsPillaged(false), LocationIsContaminated(false), DistrictIsOccupied(false),
      NeedsGreatWorkBuilding(false), NeedsPlayerRelicSlot(false), NeedsPantheon(false),
      NeededGold(0), NeedsOwnTile(false), NeedsDifferentOwnerTile(false),
      NeedsUnownedTile(false), NeedsAdjacentOwnedTile(false), NeedsVisibleLuxury(false),
      NeedsNoMilitaryUnit(false), NeedsMilitaryUnit(false),
      NeededDomainType(DomainTypes::NO_DOMAIN), NeedsAdjacentBarbarian(false),
      NeededMilitaryFormationType(MilitaryFormationTypes::NO_MILITARY_FORMATION),
      NeedsIncompleteSpaceRaceProject(false), NeedsAdjacentMountain(false),
      NeedsOnOrAdjacentNaturalWonder(false),
      NeedsOnOrAdjacentFeatureType(FeatureTypes::NO_FEATURE),
      NeedsCityGreatWorkObjectType(GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE),
      NeedsIncompleteWonder(false), NeedsResources(false), NeedsLocation(false),
      NeedsNotPlayed(false), NeedsUnitName(false), NeedsMilitaryUnitWithinXTiles(-1),
      NeedsNearbyValidUnit(false), NeedsEnemyTerritory(false), NeedsCityStateTerritory(false),
      NeedsNonHostileTerritory(false), NeedsSuzerainTerritory(false),
      NeedsUnitCanGainExperience(false) {}

} // namespace GameCore::Requirements
