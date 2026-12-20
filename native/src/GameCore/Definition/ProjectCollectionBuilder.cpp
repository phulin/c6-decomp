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
    auto row = std::make_unique<Project>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdvisorType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetAmenitiesWhileActive(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(2)));
    row->SetCost(query->GetInt(3));
    row->SetCostProgressionModel(query->GetText(4));
    row->SetCostProgressionParam1(query->GetInt(5));
    row->SetDescription(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetMaxPlayerInstances(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(7)));
    row->SetName(query->GetText(8));
    row->SetIsOuterDefenseRepair(query->GetBool(9));
    row->SetPopupText(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(10));
    row->SetPrereqCivic(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetPrereqDistrict(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetPrereqResource(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(13));
    row->SetPrereqTech(query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(14));
    row->SetProjectType(query->GetText(15));
    row->SetRequiredBuilding(query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(16));
    row->SetShortName(query->GetText(17));
    row->SetIsSpaceRace(query->GetBool(18));
    row->SetIsUnlocksFromEffect(query->GetBool(19));
    row->SetVisualBuildingType(query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(20));
    row->SetIsWMD(query->GetBool(21));
    return row.release();
}

} // namespace GameCore::Definition
