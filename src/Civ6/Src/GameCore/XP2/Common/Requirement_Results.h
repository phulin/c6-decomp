#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

} // namespace GameCore::Requirements
