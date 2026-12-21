#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206640
const char * ProjectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects";
}

// Linux XP2 RVA 0x2206650
const char * ProjectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AmenitiesWhileActive, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, MaxPlayerInstances, Name, OuterDefenseRepair, PopupText, PrereqCivic, PrereqDistrict, "
           "PrereqResource, PrereqTech, ProjectType, RequiredBuilding, ShortName, SpaceRace, UnlocksFromEffect, "
           "VisualBuildingType, WMD FROM Projects ORDER BY rowid";
}

// Linux XP2 RVA 0x2206200
Project * ProjectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241fc0
    auto* row = new Project();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAmenitiesWhileActive(Optional<int>(nullptr));
    } else {
        row->SetAmenitiesWhileActive(Optional<int>(query->GetInt(2)));
    }
    row->SetCost(query->GetInt(3));
    row->SetCostProgressionModel(query->GetText(4));
    row->SetCostProgressionParam1(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxPlayerInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxPlayerInstances(Optional<int>(query->GetInt(7)));
    }
    row->SetName(query->GetText(8));
    row->SetIsOuterDefenseRepair(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPopupText(nullptr);
    } else {
        row->SetPopupText(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqDistrict(nullptr);
    } else {
        row->SetPrereqDistrict(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqResource(nullptr);
    } else {
        row->SetPrereqResource(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(14));
    }
    row->SetProjectType(query->GetText(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredBuilding(nullptr);
    } else {
        row->SetRequiredBuilding(query->GetText(16));
    }
    row->SetShortName(query->GetText(17));
    row->SetIsSpaceRace(query->GetBool(18));
    row->SetIsUnlocksFromEffect(query->GetBool(19));
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetVisualBuildingType(nullptr);
    } else {
        row->SetVisualBuildingType(query->GetText(20));
    }
    row->SetIsWMD(query->GetBool(21));
    return row;
}

} // namespace GameCore::Definition
