#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionBuilder.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionBuilder.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.auto.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f10
    static const char * GetPropertySql();
    // XP2 declaration 0x2281f50
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference);
};

inline const char * Adjacency_YieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference) {
    adjacency_YieldChange->SetDistrictReference(districtReference);
}

class Adjacency_YieldChangeFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2281fd0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference);
};

inline const char * Adjacency_YieldChangeFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentFeature = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

class Adjacency_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282000
    static const char * GetPropertySql();
    // XP2 declaration 0x2282060
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Adjacency_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentImprovement = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282090
    static const char * GetPropertySql();
    // XP2 declaration 0x22820a0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * obsoleteCivicReference);
};

inline const char * Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.ObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetObsoleteCivicReference(value);
}

class Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22820c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22820d0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference);
};

inline const char * Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetObsoleteTechReference(value);
}

class Adjacency_YieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22820f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282100
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class Adjacency_YieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282120
    static const char * GetPropertySql();
    // XP2 declaration 0x2282130
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Adjacency_YieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class Adjacency_YieldChangeTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282150
    static const char * GetPropertySql();
    // XP2 declaration 0x22821b0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference);
};

inline const char * Adjacency_YieldChangeTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.AdjacentTerrain = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}

class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22821e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22821f0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference);
};

inline const char * Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldTypeReference(value);
}

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.Clear();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char * adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.Clear();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char * adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2a41420
const char * Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x21e7900
GameCore::Definition::Adjacency_YieldChange * Adjacency_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x221f9f0
    auto* row = new Adjacency_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentDistrict(nullptr);
    } else {
        row->SetAdjacentDistrict(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentFeature(nullptr);
    } else {
        row->SetAdjacentFeature(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentImprovement(nullptr);
    } else {
        row->SetAdjacentImprovement(query->GetText(3));
    }
    row->SetIsAdjacentNaturalWonder(query->GetBool(4));
    row->SetIsAdjacentResource(query->GetBool(5));
    row->SetAdjacentResourceClass(query->GetText(6));
    row->SetIsAdjacentRiver(query->GetBool(7));
    row->SetIsAdjacentSeaResource(query->GetBool(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentTerrain(nullptr);
    } else {
        row->SetAdjacentTerrain(query->GetText(9));
    }
    row->SetIsAdjacentWonder(query->GetBool(10));
    row->SetDescription(query->GetText(11));
    row->SetID(query->GetText(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteCivic(nullptr);
    } else {
        row->SetObsoleteCivic(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteTech(nullptr);
    } else {
        row->SetObsoleteTech(query->GetText(14));
    }
    row->SetIsOtherDistrictAdjacent(query->GetBool(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(16));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(17));
    }
    row->SetIsSelf(query->GetBool(18));
    row->SetTilesRequired(query->GetInt(19));
    row->SetYieldChange(query->GetInt(20));
    row->SetYieldType(query->GetText(21));
    return row;
}

// Linux XP2 RVA 0x21e7cc0
void ResolveReferences_Adjacency_YieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    Adjacency_YieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cd0
void ResolveReferences_Adjacency_YieldChangeFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Adjacency_YieldChangeFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7ce0
void ResolveReferences_Adjacency_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Adjacency_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7cf0
void ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d00
void ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d10
void ResolveReferences_Adjacency_YieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d20
void ResolveReferences_Adjacency_YieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Adjacency_YieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d30
void ResolveReferences_Adjacency_YieldChangeTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Adjacency_YieldChangeTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7d40
void ResolveReferences_Adjacency_YieldChangeYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7670
void Adjacency_YieldChange::SetAdjacentResourceClass(const char * adjacentResourceClass) {
    if (adjacentResourceClass) m_AdjacentResourceClass = adjacentResourceClass;
    else m_AdjacentResourceClass.Empty();
}

// Linux XP2 RVA 0x21e76f0
void Adjacency_YieldChange::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21e7710
void Adjacency_YieldChange::SetID(const char * iD) {
    if (iD) m_ID = iD;
    else m_ID.Empty();
}

// Linux XP2 RVA 0x21e78e0
void Adjacency_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Empty();
}

// Linux XP2 RVA 0x21e7ca0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Adjacency_YieldChanges";
}

// Linux XP2 RVA 0x21e7cb0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentDistrict, AdjacentFeature, AdjacentImprovement, AdjacentNaturalWonder, "
           "AdjacentResource, AdjacentResourceClass, AdjacentRiver, AdjacentSeaResource, AdjacentTerrain, "
           "AdjacentWonder, Description, ID, ObsoleteCivic, ObsoleteTech, OtherDistrictAdjacent, PrereqCivic, "
           "PrereqTech, Self, TilesRequired, YieldChange, YieldType FROM Adjacency_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
