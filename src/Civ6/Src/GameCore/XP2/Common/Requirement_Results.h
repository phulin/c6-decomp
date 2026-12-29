#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Requirements {

struct Results {
    bool MeetsRequirements;
    bool FullFailure;
    bool bInProgress;
    GameCore::BuildingTypes NeededBuilding;
    GameCore::BuildingTypes NeededBuildingTheSecond;
    GameCore::BuildingTypes NeededBuildingTheThird;
    GameCore::BuildingTypes NeededMissingBuilding;
    GameCore::CivicTypes NeededCivic;
    GameCore::DistrictTypes NeededDistrict;
    GameCore::DistrictTypes NeededAdjacentDistrict;
    int NeededPopulation;
    GameCore::TechTypes NeededTech;
    bool AlreadyExists;
    bool IsOccupied;
    bool DistrictIsPillaged;
    bool LocationIsContaminated;
    bool DistrictIsOccupied;
    bool NeedsGreatWorkBuilding;
    bool NeedsPlayerRelicSlot;
    bool NeedsPantheon;
    GameCore::FixedPoint NeededGold;
    bool NeedsOwnTile;
    bool NeedsDifferentOwnerTile;
    bool NeedsUnownedTile;
    bool NeedsAdjacentOwnedTile;
    bool NeedsVisibleLuxury;
    bool NeedsNoMilitaryUnit;
    bool NeedsMilitaryUnit;
    GameCore::DomainTypes NeededDomainType;
    bool NeedsAdjacentBarbarian;
    GameCore::MilitaryFormationTypes NeededMilitaryFormationType;
    bool NeedsIncompleteSpaceRaceProject;
    bool NeedsAdjacentMountain;
    bool NeedsOnOrAdjacentNaturalWonder;
    GameCore::FeatureTypes NeedsOnOrAdjacentFeatureType;
    GameCore::GreatWorkObjectTypes NeedsCityGreatWorkObjectType;
    bool NeedsIncompleteWonder;
    bool NeedsResources;
    bool NeedsLocation;
    bool NeedsNotPlayed;
    bool NeedsUnitName;
    int NeedsMilitaryUnitWithinXTiles;
    bool NeedsNearbyValidUnit;
    bool NeedsEnemyTerritory;
    bool NeedsCityStateTerritory;
    bool NeedsNonHostileTerritory;
    bool NeedsSuzerainTerritory;
    bool NeedsUnitCanGainExperience;
    // XP2 declaration 0x1fe2a10
    Results();
};

inline Results::Results()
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
}
