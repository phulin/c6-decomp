#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.parts/Building_YieldDistrictCopy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.parts/Building_YieldPerEra.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BuildingAdjacentDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22845b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22845e0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference);
};

inline const char * BuildingAdjacentDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Buildings as T2 on T2.AdjacentDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingAdjacentDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::District * value) {
    row->SetAdjacentDistrictReference(value);
}

class BuildingAdjacentImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284600
    static const char * GetPropertySql();
    // XP2 declaration 0x2284610
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference);
};

inline const char * BuildingAdjacentImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Buildings as T2 on T2.AdjacentImprovement = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingAdjacentImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Improvement * value) {
    row->SetAdjacentImprovementReference(value);
}

class BuildingAdjacentResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284630
    static const char * GetPropertySql();
    // XP2 declaration 0x2284640
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference);
};

inline const char * BuildingAdjacentResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Buildings as T2 on T2.AdjacentResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingAdjacentResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Resource * value) {
    row->SetAdjacentResourceReference(value);
}

class BuildingCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange> > {
public:
    // XP2 declaration 0x2284660
    static const char * GetPropertySql();
    // XP2 declaration 0x22846f0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

inline const char * BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_CitizenYieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(Building * building, Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    building->SetCitizenYieldChangesReference(std::move(citizenYieldChangesReference));
}

class BuildingCityAdjacentTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22849e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22849f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};

inline const char * BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Buildings as T2 on T2.CityAdjacentTerrain = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Terrain * value) {
    row->SetCityAdjacentTerrainReference(value);
}

class BuildingDependentBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingDependentBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2284a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2284a50
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
};

inline const char * BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.Building = T1.BuildingType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReferenceCollection && dependentBuildingCollection) {
    building->SetDependentBuildingCollection(std::move(dependentBuildingCollection));
}

class BuildingGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint> > {
public:
    // XP2 declaration 0x2284d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2284dc0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

inline const char * BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatPersonPoints as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(Building * building, Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    building->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}

class BuildingGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork> > {
public:
    // XP2 declaration 0x22850b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285140
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
};

inline const char * BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatWorks as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(Building * building, Building_GreatWorkReferenceCollection && greatWorkCollection) {
    building->SetGreatWorkCollection(std::move(greatWorkCollection));
}

class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> > {
public:
    // XP2 declaration 0x2285430
    static const char * GetPropertySql();
    // XP2 declaration 0x22854c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
};

inline const char * BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(Building * building, MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    building->SetMutuallyExclusiveBuildingReference(std::move(mutuallyExclusiveBuildingReference));
}

class BuildingPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x22857b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

inline const char * BuildingPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "inner join Buildings as T3 on T3.BuildingType = T2.Building "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingPrereqBuildingCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReferenceCollection && prereqBuildingCollection) {
    building->SetPrereqBuildingCollection(std::move(prereqBuildingCollection));
}

class BuildingPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22857e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * BuildingPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Buildings as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class BuildingPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285810
    static const char * GetPropertySql();
    // XP2 declaration 0x2285820
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference);
};

inline const char * BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Buildings as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

class BuildingPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285840
    static const char * GetPropertySql();
    // XP2 declaration 0x2285850
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * BuildingPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Buildings as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class BuildingPurchaseYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPurchaseYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285870
    static const char * GetPropertySql();
    // XP2 declaration 0x2285880
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference);
};

inline const char * BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Buildings as T2 on T2.PurchaseYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Yield * value) {
    row->SetPurchaseYieldReference(value);
}

class BuildingReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x22858a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285930
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
};

inline const char * BuildingReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.ReplacesBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingReplacedByCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReplaceReferenceCollection && replacedByCollection) {
    building->SetReplacedByCollection(std::move(replacedByCollection));
}

class BuildingReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x2285c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c30
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
};

inline const char * BuildingReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.CivUniqueBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingReplacesCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReplaceReferenceCollection && replacesCollection) {
    building->SetReplacesCollection(std::move(replacesCollection));
}

class BuildingRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2285c50
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c90
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};

inline const char * BuildingRequiredFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Building_RequiredFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingRequiredFeaturesPropertyBuilder::AssignProperty(Building * building, FeatureReferenceCollection && requiredFeatures) {
    building->SetRequiredFeatures(std::move(requiredFeatures));
}

class BuildingStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x2285f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2286000
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

inline const char * BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(Building * building, StartingBuildingReferenceCollection && startingBuildingCollection) {
    building->SetStartingBuildingCollection(std::move(startingBuildingCollection));
}

class BuildingTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22862f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2286300
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference);
};

inline const char * BuildingTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Buildings as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

class BuildingUnitsPermittedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingUnitsPermittedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2286320
    static const char * GetPropertySql();
    // XP2 declaration 0x2286360
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};

inline const char * BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(Building * building, UnitReferenceCollection && unitsPermittedCollection) {
    building->SetUnitsPermittedCollection(std::move(unitsPermittedCollection));
}

class BuildingValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2286640
    static const char * GetPropertySql();
    // XP2 declaration 0x2286650
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};

inline const char * BuildingValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Building_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingValidFeaturesPropertyBuilder::AssignProperty(Building * building, FeatureReferenceCollection && validFeatures) {
    building->SetValidFeatures(std::move(validFeatures));
}

class BuildingValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2286670
    static const char * GetPropertySql();
    // XP2 declaration 0x22866b0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

inline const char * BuildingValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Building_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingValidTerrainsPropertyBuilder::AssignProperty(Building * building, TerrainReferenceCollection && validTerrains) {
    building->SetValidTerrains(std::move(validTerrains));
}

class BuildingYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> > {
public:
    // XP2 declaration 0x2286990
    static const char * GetPropertySql();
    // XP2 declaration 0x2286a20
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
};

inline const char * BuildingYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingYieldChangesPropertyBuilder::AssignProperty(Building * building, Building_YieldChangeReferenceCollection && yieldChanges) {
    building->SetYieldChanges(std::move(yieldChanges));
}

class BuildingYieldDistrictCopyReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy> > {
public:
    // XP2 declaration 0x2286d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2286da0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};

inline const char * BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldDistrictCopies as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(Building * building, Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    building->SetYieldDistrictCopyReference(std::move(yieldDistrictCopyReference));
}

class BuildingYieldsPerEraPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra> > {
public:
    // XP2 declaration 0x2287090
    static const char * GetPropertySql();
    // XP2 declaration 0x2287120
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};

inline const char * BuildingYieldsPerEraPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldsPerEra as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void BuildingYieldsPerEraPropertyBuilder::AssignProperty(Building * building, Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    building->SetYieldsPerEra(std::move(yieldsPerEra));
}

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) {
        m_AdjacentDistrict = adjacentDistrict;
        m_AdjacentDistrictHash = GameCore::Utilities::MakeHash(adjacentDistrict);
    } else {
        m_AdjacentDistrict.Clear();
        m_AdjacentDistrictHash = 0;
    }
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char * adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.Clear();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char * cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char * governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.Clear();
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) {
        m_PurchaseYield = purchaseYield;
        m_PurchaseYieldHash = GameCore::Utilities::MakeHash(purchaseYield);
    } else {
        m_PurchaseYield.Clear();
        m_PurchaseYieldHash = 0;
    }
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char * quote) {
    if (quote) m_Quote = quote;
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char * quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.Clear();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x2278f70
// Linux XP2 RVA 0x2279110

// Linux XP2 RVA 0x21ecd30
Building * BuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2224640
    auto* row = new Building();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentCapital(query->GetBool(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentDistrict(nullptr);
    } else {
        row->SetAdjacentDistrict(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentImprovement(nullptr);
    } else {
        row->SetAdjacentImprovement(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentResource(nullptr);
    } else {
        row->SetAdjacentResource(query->GetText(4));
    }
    row->SetIsAdjacentToMountain(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(6));
    }
    row->SetIsAllowsHolyCity(query->GetBool(7));
    row->SetBuildingType(query->GetText(8));
    row->SetIsCapital(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCitizenSlots(Optional<int>(nullptr));
    } else {
        row->SetCitizenSlots(Optional<int>(query->GetInt(10)));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCityAdjacentTerrain(nullptr);
    } else {
        row->SetCityAdjacentTerrain(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsCoast(Optional<bool>(nullptr));
    } else {
        row->SetIsCoast(Optional<bool>(query->GetBool(12)));
    }
    row->SetCost(query->GetInt(13));
    row->SetDefenseModifier(query->GetInt(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(15));
    }
    row->SetIsEnabledByReligion(query->GetBool(16));
    row->SetEntertainment(query->GetInt(17));
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentTierRequirement(nullptr);
    } else {
        row->SetGovernmentTierRequirement(query->GetText(18));
    }
    row->SetGrantFortification(query->GetInt(19));
    row->SetHousing(query->GetInt(20));
    row->SetIsInternalOnly(query->GetBool(21));
    row->SetIsIsWonder(query->GetBool(22));
    row->SetMaintenance(query->GetInt(23));
    row->SetMaxPlayerInstances(query->GetInt(24));
    row->SetMaxWorldInstances(query->GetInt(25));
    row->SetIsMustBeAdjacentLand(query->GetBool(26));
    row->SetIsMustBeLake(query->GetBool(27));
    row->SetIsMustNotBeLake(query->GetBool(28));
    row->SetIsMustPurchase(query->GetBool(29));
    row->SetName(query->GetText(30));
    row->SetObsoleteEra(query->GetText(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOuterDefenseHitPoints(Optional<int>(nullptr));
    } else {
        row->SetOuterDefenseHitPoints(Optional<int>(query->GetInt(32)));
    }
    row->SetOuterDefenseStrength(query->GetInt(33));
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(34));
    }
    if (query->ColumnType(35) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqDistrict(nullptr);
    } else {
        row->SetPrereqDistrict(query->GetText(35));
    }
    if (query->ColumnType(36) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(36));
    }
    if (query->ColumnType(37) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPurchaseYield(nullptr);
    } else {
        row->SetPurchaseYield(query->GetText(37));
    }
    if (query->ColumnType(38) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuote(nullptr);
    } else {
        row->SetQuote(query->GetText(38));
    }
    if (query->ColumnType(39) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuoteAudio(nullptr);
    } else {
        row->SetQuoteAudio(query->GetText(39));
    }
    row->SetRegionalRange(query->GetInt(40));
    row->SetIsRequiresAdjacentRiver(query->GetBool(41));
    row->SetIsRequiresPlacement(query->GetBool(42));
    row->SetIsRequiresReligion(query->GetBool(43));
    row->SetIsRequiresRiver(query->GetBool(44));
    if (query->ColumnType(45) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(45));
    }
    if (query->ColumnType(46) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsUnlocksGovernmentPolicy(Optional<bool>(nullptr));
    } else {
        row->SetIsUnlocksGovernmentPolicy(Optional<bool>(query->GetBool(46)));
    }
    return row;
}

// Linux XP2 RVA 0x21ed560
void ResolveReferences_BuildingAdjacentDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingAdjacentDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed570
void ResolveReferences_BuildingAdjacentImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    BuildingAdjacentImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed580
void ResolveReferences_BuildingAdjacentResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    BuildingAdjacentResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed590
void ResolveReferences_BuildingCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_CitizenYieldChangeCollection & targets) {
    BuildingCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5a0
void ResolveReferences_BuildingCityAdjacentTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingCityAdjacentTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5b0
void ResolveReferences_BuildingDependentBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingDependentBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5c0
void ResolveReferences_BuildingGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatPersonPointCollection & targets) {
    BuildingGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5d0
void ResolveReferences_BuildingGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_GreatWorkCollection & targets) {
    BuildingGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5e0
void ResolveReferences_BuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::MutuallyExclusiveBuildingCollection & targets) {
    BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed5f0
void ResolveReferences_BuildingPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingPrereqBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed600
void ResolveReferences_BuildingPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    BuildingPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed610
void ResolveReferences_BuildingPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    BuildingPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed620
void ResolveReferences_BuildingPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    BuildingPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed630
void ResolveReferences_BuildingPurchaseYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    BuildingPurchaseYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed640
void ResolveReferences_BuildingReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed650
void ResolveReferences_BuildingReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::BuildingReplaceCollection & targets) {
    BuildingReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed660
void ResolveReferences_BuildingRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed670
void ResolveReferences_BuildingStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    BuildingStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed680
void ResolveReferences_BuildingTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    BuildingTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed690
void ResolveReferences_BuildingUnitsPermittedCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    BuildingUnitsPermittedCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6a0
void ResolveReferences_BuildingValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    BuildingValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6b0
void ResolveReferences_BuildingValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    BuildingValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6c0
void ResolveReferences_BuildingYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldChangeCollection & targets) {
    BuildingYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6d0
void ResolveReferences_BuildingYieldDistrictCopyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldDistrictCopyCollection & targets) {
    BuildingYieldDistrictCopyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6e0
void ResolveReferences_BuildingYieldsPerEra(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingCollection & rows, const GameCore::Definition::Building_YieldPerEraCollection & targets) {
    BuildingYieldsPerEraPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec840
void Building::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ec9d0
void Building::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21ec9f0
void Building::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Empty();
}

// Linux XP2 RVA 0x21ed540
const char * BuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings";
}

// Linux XP2 RVA 0x21ed550
const char * BuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentCapital, AdjacentDistrict, AdjacentImprovement, AdjacentResource, "
           "AdjacentToMountain, AdvisorType, AllowsHolyCity, BuildingType, Capital, CitizenSlots, "
           "CityAdjacentTerrain, Coast, Cost, DefenseModifier, Description, EnabledByReligion, Entertainment, "
           "GovernmentTierRequirement, GrantFortification, Housing, InternalOnly, IsWonder, Maintenance, "
           "MaxPlayerInstances, MaxWorldInstances, MustBeAdjacentLand, MustBeLake, MustNotBeLake, MustPurchase, "
           "Name, ObsoleteEra, OuterDefenseHitPoints, OuterDefenseStrength, PrereqCivic, PrereqDistrict, "
           "PrereqTech, PurchaseYield, Quote, QuoteAudio, RegionalRange, RequiresAdjacentRiver, "
           "RequiresPlacement, RequiresReligion, RequiresRiver, TraitType, UnlocksGovernmentPolicy FROM "
           "Buildings ORDER BY rowid";
}

} // namespace GameCore::Definition
