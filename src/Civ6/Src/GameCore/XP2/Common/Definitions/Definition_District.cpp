#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.parts/District_CitizenGreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrict.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> > {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};

inline const char * DistrictAdjacencyAppealYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacent_AppealYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictAdjacencyAppealYieldChangesPropertyBuilder::AssignProperty(District * district, Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    district->SetAdjacencyAppealYieldChanges(std::move(adjacencyAppealYieldChanges));
}

class DistrictAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> > {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

inline const char * DistrictAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_Adjacencies as T1 inner join Districts as T2 "
           "on T2.DistrictType = T1.DistrictType where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictAdjacencyYieldChangesPropertyBuilder::AssignProperty(District * district, District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    district->SetAdjacencyYieldChanges(std::move(adjacencyYieldChanges));
}

class DistrictAppealHousingChangeReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAppealHousingChangeReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange> > {
public:
    // XP2 declaration 0x228d8f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d980
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference);
};

inline const char * DistrictAppealHousingChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AppealHousingChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictAppealHousingChangeReferencePropertyBuilder::AssignProperty(District * district, AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    district->SetAppealHousingChangeReference(std::move(appealHousingChangeReference));
}

class DistrictBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x228dc70
    static const char * GetPropertySql();
    // XP2 declaration 0x228dc80
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

inline const char * DistrictBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictBuildingCollectionReferencePropertyBuilder::AssignProperty(District * district, BuildingReferenceCollection && buildingCollectionReference) {
    district->SetBuildingCollectionReference(std::move(buildingCollectionReference));
}

class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint> > {
public:
    // XP2 declaration 0x228dca0
    static const char * GetPropertySql();
    // XP2 declaration 0x228dd30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};

inline const char * DistrictCitizenGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenGreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictCitizenGreatPersonPointsReferencePropertyBuilder::AssignProperty(District * district, District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    district->SetCitizenGreatPersonPointsReference(std::move(citizenGreatPersonPointsReference));
}

class DistrictCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange> > {
public:
    // XP2 declaration 0x228e020
    static const char * GetPropertySql();
    // XP2 declaration 0x228e0b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

inline const char * DistrictCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictCitizenYieldChangesReferencePropertyBuilder::AssignProperty(District * district, District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    district->SetCitizenYieldChangesReference(std::move(citizenYieldChangesReference));
}

class DistrictExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict> > {
public:
    // XP2 declaration 0x228e3a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228e430
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};

inline const char * DistrictExclusionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ExcludedDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictExclusionReferencePropertyBuilder::AssignProperty(District * district, ExcludedDistrictReferenceCollection && exclusionReference) {
    district->SetExclusionReference(std::move(exclusionReference));
}

class DistrictGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint> > {
public:
    // XP2 declaration 0x228e720
    static const char * GetPropertySql();
    // XP2 declaration 0x228e7b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

inline const char * DistrictGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_GreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictGreatPersonPointsReferencePropertyBuilder::AssignProperty(District * district, District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    district->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}

class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> > {
public:
    // XP2 declaration 0x228eaa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228eb30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
};

inline const char * DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(District * district, MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    district->SetMutuallyExclusiveDistrictReference(std::move(mutuallyExclusiveDistrictReference));
}

class DistrictPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee20
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee30
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * DistrictPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Districts as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DistrictPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class DistrictPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee50
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee60
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * DistrictPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Districts as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DistrictPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class DistrictProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x228ee80
    static const char * GetPropertySql();
    // XP2 declaration 0x228eec0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

inline const char * DistrictProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictProjectCollectionPropertyBuilder::AssignProperty(District * district, ProjectReferenceCollection && projectCollection) {
    district->SetProjectCollection(std::move(projectCollection));
}

class DistrictReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f1a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f230
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
};

inline const char * DistrictReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.ReplacesDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictReplacedByCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacedByCollection) {
    district->SetReplacedByCollection(std::move(replacedByCollection));
}

class DistrictReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f520
    static const char * GetPropertySql();
    // XP2 declaration 0x228f530
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};

inline const char * DistrictReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.CivUniqueDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictReplacesCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacesCollection) {
    district->SetReplacesCollection(std::move(replacesCollection));
}

class DistrictRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x228f550
    static const char * GetPropertySql();
    // XP2 declaration 0x228f560
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};

inline const char * DistrictRequiredFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join District_RequiredFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictRequiredFeaturesPropertyBuilder::AssignProperty(District * district, FeatureReferenceCollection && requiredFeatures) {
    district->SetRequiredFeatures(std::move(requiredFeatures));
}

class DistrictStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x228f580
    static const char * GetPropertySql();
    // XP2 declaration 0x228f590
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

inline const char * DistrictStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictStartingBuildingCollectionPropertyBuilder::AssignProperty(District * district, StartingBuildingReferenceCollection && startingBuildingCollection) {
    district->SetStartingBuildingCollection(std::move(startingBuildingCollection));
}

class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> > {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

inline const char * DistrictTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_TradeRouteYields as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictTradeRouteYieldChangesPropertyBuilder::AssignProperty(District * district, District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    district->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}

class DistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f930
    static const char * GetPropertySql();
    // XP2 declaration 0x228f940
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference);
};

inline const char * DistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Districts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

class DistrictValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x228f960
    static const char * GetPropertySql();
    // XP2 declaration 0x228f970
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

inline const char * DistrictValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join District_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void DistrictValidTerrainsPropertyBuilder::AssignProperty(District * district, TerrainReferenceCollection && validTerrains) {
    district->SetValidTerrains(std::move(validTerrains));
}

// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x227ad20
// Linux XP2 RVA 0x227ae70

void District::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4bb0
District * DistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222e470
    auto* row = new District();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentToLand(query->GetBool(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(2));
    }
    row->SetAirSlots(query->GetInt(3));
    row->SetIsAllowsHolyCity(query->GetBool(4));
    row->SetAppeal(query->GetInt(5));
    row->SetIsAqueduct(query->GetBool(6));
    row->SetIsCanAttack(query->GetBool(7));
    row->SetIsCaptureRemovesBuildings(query->GetBool(8));
    row->SetIsCaptureRemovesCityDefenses(query->GetBool(9));
    row->SetIsCaptureRemovesDistrict(query->GetBool(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCitizenSlots(Optional<int>(nullptr));
    } else {
        row->SetCitizenSlots(Optional<int>(query->GetInt(11)));
    }
    row->SetIsCityCenter(query->GetBool(12));
    row->SetCityStrengthModifier(query->GetInt(13));
    row->SetIsCoast(query->GetBool(14));
    row->SetCost(query->GetInt(15));
    row->SetCostProgressionModel(query->GetText(16));
    row->SetCostProgressionParam1(query->GetInt(17));
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(18));
    }
    row->SetDistrictType(query->GetText(19));
    row->SetEntertainment(query->GetInt(20));
    row->SetIsFreeEmbark(query->GetBool(21));
    if (query->ColumnType(22) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHitPoints(Optional<int>(nullptr));
    } else {
        row->SetHitPoints(Optional<int>(query->GetInt(22)));
    }
    row->SetHousing(query->GetInt(23));
    row->SetIsInternalOnly(query->GetBool(24));
    row->SetMaintenance(query->GetInt(25));
    row->SetMaxPerPlayer(query->GetFloat(26));
    row->SetMilitaryDomain(query->GetText(27));
    row->SetName(query->GetText(28));
    row->SetIsNoAdjacentCity(query->GetBool(29));
    row->SetIsOnePerCity(query->GetBool(30));
    row->SetPlunderAmount(query->GetInt(31));
    row->SetPlunderType(query->GetText(32));
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(34));
    }
    row->SetIsRequiresPlacement(query->GetBool(35));
    row->SetIsRequiresPopulation(query->GetBool(36));
    row->SetIsTradeEmbark(query->GetBool(37));
    if (query->ColumnType(38) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(38));
    }
    row->SetTravelTime(query->GetInt(39));
    if (query->ColumnType(40) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsZOC(Optional<bool>(nullptr));
    } else {
        row->SetIsZOC(Optional<bool>(query->GetBool(40)));
    }
    return row;
}

// Linux XP2 RVA 0x21f51f0
void ResolveReferences_DistrictAdjacencyAppealYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::Adjacent_AppealYieldChangeCollection & targets) {
    DistrictAdjacencyAppealYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5200
void ResolveReferences_DistrictAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_AdjacencyCollection & targets) {
    DistrictAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5210
void ResolveReferences_DistrictAppealHousingChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::AppealHousingChangeCollection & targets) {
    DistrictAppealHousingChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5220
void ResolveReferences_DistrictBuildingCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    DistrictBuildingCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5230
void ResolveReferences_DistrictCitizenGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenGreatPersonPointCollection & targets) {
    DistrictCitizenGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5240
void ResolveReferences_DistrictCitizenYieldChangesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_CitizenYieldChangeCollection & targets) {
    DistrictCitizenYieldChangesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5250
void ResolveReferences_DistrictExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ExcludedDistrictCollection & targets) {
    DistrictExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5260
void ResolveReferences_DistrictGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_GreatPersonPointCollection & targets) {
    DistrictGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5270
void ResolveReferences_DistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::MutuallyExclusiveDistrictCollection & targets) {
    DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5280
void ResolveReferences_DistrictPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    DistrictPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5290
void ResolveReferences_DistrictPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    DistrictPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52a0
void ResolveReferences_DistrictProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    DistrictProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52b0
void ResolveReferences_DistrictReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacedByCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52c0
void ResolveReferences_DistrictReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::DistrictReplaceCollection & targets) {
    DistrictReplacesCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52d0
void ResolveReferences_DistrictRequiredFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    DistrictRequiredFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52e0
void ResolveReferences_DistrictStartingBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::StartingBuildingCollection & targets) {
    DistrictStartingBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f52f0
void ResolveReferences_DistrictTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::District_TradeRouteYieldCollection & targets) {
    DistrictTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5300
void ResolveReferences_DistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    DistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5310
void ResolveReferences_DistrictValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    DistrictValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f48d0
void District::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x21f4980
void District::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f49c0
void District::SetMilitaryDomain(const char * militaryDomain) {
    if (militaryDomain) {
        m_MilitaryDomain = militaryDomain;
        m_MilitaryDomainHash = GameCore::Utilities::MakeHash(militaryDomain);
    } else {
        m_MilitaryDomain.Empty();
        m_MilitaryDomainHash = 0;
    }
}

// Linux XP2 RVA 0x21f4a00
void District::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f51d0
const char * DistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts";
}

// Linux XP2 RVA 0x21f51e0
const char * DistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, AdvisorType, AirSlots, AllowsHolyCity, Appeal, Aqueduct, CanAttack, "
           "CaptureRemovesBuildings, CaptureRemovesCityDefenses, CaptureRemovesDistrict, CitizenSlots, "
           "CityCenter, CityStrengthModifier, Coast, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, DistrictType, Entertainment, FreeEmbark, HitPoints, Housing, InternalOnly, Maintenance,"
           " MaxPerPlayer, MilitaryDomain, Name, NoAdjacentCity, OnePerCity, PlunderAmount, PlunderType, "
           "PrereqCivic, PrereqTech, RequiresPlacement, RequiresPopulation, TradeEmbark, TraitType, TravelTime, "
           "ZOC FROM Districts ORDER BY rowid";
}

} // namespace GameCore::Definition
