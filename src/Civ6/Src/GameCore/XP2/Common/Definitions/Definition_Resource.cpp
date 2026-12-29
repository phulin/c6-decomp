#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ResourceHarvestsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> > {
public:
    // XP2 declaration 0x231f870
    static const char * GetPropertySql();
    // XP2 declaration 0x231f900
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
};

inline const char * ResourceHarvestsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_Harvests as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceHarvestsPropertyBuilder::AssignProperty(Resource * resource, Resource_HarvestReferenceCollection && harvests) {
    resource->SetHarvests(std::move(harvests));
}

class ResourceImprovementAdjacentResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x231fbf0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc00
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
};

inline const char * ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    resource->SetImprovementAdjacentResourceCollection(std::move(improvementAdjacentResourceCollection));
}

class ResourceImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
public:
    // XP2 declaration 0x231fc20
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc30
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
};

inline const char * ResourceImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceImprovementCollectionPropertyBuilder::AssignProperty(Resource * resource, Improvement_ValidResourceReferenceCollection && improvementCollection) {
    resource->SetImprovementCollection(std::move(improvementCollection));
}

class ResourcePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x231fc50
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc60
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * ResourcePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Resources as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ResourcePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class ResourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x231fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc90
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * ResourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resources as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ResourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class ResourceResourceProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x231fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcc0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
};

inline const char * ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.PrereqResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(Resource * resource, ProjectReferenceCollection && resourceProjectCollection) {
    resource->SetResourceProjectCollection(std::move(resourceProjectCollection));
}

class ResourceStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x231fce0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcf0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

inline const char * ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    resource->SetStartBiasResourceCollection(std::move(startBiasResourceCollection));
}

class ResourceStrategicUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x231fd10
    static const char * GetPropertySql();
    // XP2 declaration 0x231fd20
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
};

inline const char * ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.StrategicResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(Resource * resource, UnitReferenceCollection && strategicUnitCollection) {
    resource->SetStrategicUnitCollection(std::move(strategicUnitCollection));
}

class ResourceTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> > {
public:
    // XP2 declaration 0x231fd40
    static const char * GetPropertySql();
    // XP2 declaration 0x231fdd0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

inline const char * ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_TradeRouteYields as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(Resource * resource, Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    resource->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}

class ResourceValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x23200c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23200d0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

inline const char * ResourceValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Resource_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Resources as T3 on T3.ResourceType = T2.ResourceType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceValidTerrainsPropertyBuilder::AssignProperty(Resource * resource, TerrainReferenceCollection && validTerrains) {
    resource->SetValidTerrains(std::move(validTerrains));
}

class ResourceYieldChangeCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
public:
    // XP2 declaration 0x23200f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320180
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
};

inline const char * ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(Resource * resource, Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    resource->SetYieldChangeCollection(std::move(yieldChangeCollection));
}

// Linux XP2 RVA 0x227fb50
// Linux XP2 RVA 0x227fc10

// Linux XP2 RVA 0x22151a0
void Resource::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2215200
void Resource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x22152e0
GameCore::Definition::Resource * ResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b500
    auto* row = new Resource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentToLand(query->GetBool(1));
    row->SetIsClumped(query->GetBool(2));
    row->SetFrequency(query->GetInt(3));
    row->SetHappiness(query->GetInt(4));
    row->SetIsLakeEligible(query->GetBool(5));
    row->SetName(query->GetText(6));
    row->SetIsNoRiver(query->GetBool(7));
    row->SetPeakEra(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(10));
    }
    row->SetIsRequiresRiver(query->GetBool(11));
    row->SetResourceClassType(query->GetText(12));
    row->SetResourceType(query->GetText(13));
    row->SetRevealedEra(query->GetInt(14));
    row->SetSeaFrequency(query->GetInt(15));
    return row;
}

// Linux XP2 RVA 0x22118f0
void ResolveReferences_ResourceHarvests(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_HarvestCollection & targets) {
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211900
void ResolveReferences_ResourceImprovementAdjacentResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211910
void ResolveReferences_ResourceImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211920
void ResolveReferences_ResourcePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211930
void ResolveReferences_ResourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211940
void ResolveReferences_ResourceResourceProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211950
void ResolveReferences_ResourceStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211960
void ResolveReferences_ResourceStrategicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211970
void ResolveReferences_ResourceTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_TradeRouteYieldCollection & targets) {
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211980
void ResolveReferences_ResourceValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211990
void ResolveReferences_ResourceYieldChangeCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215160
void Resource::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2215180
void Resource::SetPeakEra(const char * peakEra) {
    if (peakEra) m_PeakEra = peakEra;
    else m_PeakEra.Empty();
}

// Linux XP2 RVA 0x2215260
void Resource::SetResourceClassType(const char * resourceClassType) {
    if (resourceClassType) {
        m_ResourceClassType = resourceClassType;
        m_ResourceClassTypeHash = GameCore::Utilities::MakeHash(resourceClassType);
    } else {
        m_ResourceClassType.Empty();
        m_ResourceClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22152a0
void Resource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2215520
const char * ResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resources";
}

// Linux XP2 RVA 0x2215530
const char * ResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, Clumped, Frequency, Happiness, LakeEligible, Name, NoRiver, PeakEra, "
           "PrereqCivic, PrereqTech, RequiresRiver, ResourceClassType, ResourceType, RevealedEra, SeaFrequency "
           "FROM Resources ORDER BY rowid";
}

} // namespace GameCore::Definition
