#pragma once

#if 0 // XP2 scaffold
// GameCore::Requirements::Results
namespace GameCore::Requirements {
struct Results {
public:
    bool MeetsRequirements;  // offset 0x0
    bool FullFailure;  // offset 0x1
    bool bInProgress;  // offset 0x2
    GameCore::BuildingTypes NeededBuilding;  // offset 0x4
    GameCore::BuildingTypes NeededBuildingTheSecond;  // offset 0x8
    GameCore::BuildingTypes NeededBuildingTheThird;  // offset 0xc
    GameCore::BuildingTypes NeededMissingBuilding;  // offset 0x10
    GameCore::CivicTypes NeededCivic;  // offset 0x14
    GameCore::DistrictTypes NeededDistrict;  // offset 0x18
    GameCore::DistrictTypes NeededAdjacentDistrict;  // offset 0x1c
    int NeededPopulation;  // offset 0x20
    GameCore::TechTypes NeededTech;  // offset 0x24
    bool AlreadyExists;  // offset 0x28
    bool IsOccupied;  // offset 0x29
    bool DistrictIsPillaged;  // offset 0x2a
    bool LocationIsContaminated;  // offset 0x2b
    bool DistrictIsOccupied;  // offset 0x2c
    bool NeedsGreatWorkBuilding;  // offset 0x2d
    bool NeedsPlayerRelicSlot;  // offset 0x2e
    bool NeedsPantheon;  // offset 0x2f
    GameCore::FixedPoint NeededGold;  // offset 0x30
    bool NeedsOwnTile;  // offset 0x34
    bool NeedsDifferentOwnerTile;  // offset 0x35
    bool NeedsUnownedTile;  // offset 0x36
    bool NeedsAdjacentOwnedTile;  // offset 0x37
    bool NeedsVisibleLuxury;  // offset 0x38
    bool NeedsNoMilitaryUnit;  // offset 0x39
    bool NeedsMilitaryUnit;  // offset 0x3a
    GameCore::DomainTypes NeededDomainType;  // offset 0x3c
    bool NeedsAdjacentBarbarian;  // offset 0x40
    GameCore::MilitaryFormationTypes NeededMilitaryFormationType;  // offset 0x44
    bool NeedsIncompleteSpaceRaceProject;  // offset 0x48
    bool NeedsAdjacentMountain;  // offset 0x49
    bool NeedsOnOrAdjacentNaturalWonder;  // offset 0x4a
    GameCore::FeatureTypes NeedsOnOrAdjacentFeatureType;  // offset 0x4c
    GameCore::GreatWorkObjectTypes NeedsCityGreatWorkObjectType;  // offset 0x50
    bool NeedsIncompleteWonder;  // offset 0x54
    bool NeedsResources;  // offset 0x55
    bool NeedsLocation;  // offset 0x56
    bool NeedsNotPlayed;  // offset 0x57
    bool NeedsUnitName;  // offset 0x58
    int NeedsMilitaryUnitWithinXTiles;  // offset 0x5c
    bool NeedsNearbyValidUnit;  // offset 0x60
    bool NeedsEnemyTerritory;  // offset 0x61
    bool NeedsCityStateTerritory;  // offset 0x62
    bool NeedsNonHostileTerritory;  // offset 0x63
    bool NeedsSuzerainTerritory;  // offset 0x64
    bool NeedsUnitCanGainExperience;  // offset 0x65
    // XP2 declaration 0x1fe2a10  stock constructor
    Results();
};
}
#endif // XP2 scaffold
