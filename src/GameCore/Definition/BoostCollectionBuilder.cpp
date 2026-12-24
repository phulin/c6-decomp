#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostCollectionBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ebf90
const char * BoostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Boosts";
}

// Linux XP2 RVA 0x21ebfa0
const char * BoostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Boost, BoostClass, BoostID, BoostingCivicType, BoostingTechType, BuildingType, "
           "CivicType, DistrictType, GovernmentSlotType, GovernmentTierType, ImprovementType, NumItems, "
           "RequirementSetId, RequiresResource, ResourceType, TechnologyType, TriggerDescription, TriggerId, "
           "TriggerLongDescription, Unit1Type, Unit2Type FROM Boosts ORDER BY rowid";
}

// Linux XP2 RVA 0x21ebb60
Boost * BoostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2223520
    auto* row = new Boost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoost(query->GetInt(1));
    row->SetBoostClass(query->GetText(2));
    row->SetBoostID(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBoostingCivicType(nullptr);
    } else {
        row->SetBoostingCivicType(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBoostingTechType(nullptr);
    } else {
        row->SetBoostingTechType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBuildingType(nullptr);
    } else {
        row->SetBuildingType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivicType(nullptr);
    } else {
        row->SetCivicType(query->GetText(7));
    }
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDistrictType(nullptr);
    } else {
        row->SetDistrictType(query->GetText(8));
    }
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentSlotType(nullptr);
    } else {
        row->SetGovernmentSlotType(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentTierType(nullptr);
    } else {
        row->SetGovernmentTierType(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetImprovementType(nullptr);
    } else {
        row->SetImprovementType(query->GetText(11));
    }
    row->SetNumItems(query->GetInt(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequirementSetId(nullptr);
    } else {
        row->SetRequirementSetId(query->GetText(13));
    }
    row->SetIsRequiresResource(query->GetBool(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTechnologyType(nullptr);
    } else {
        row->SetTechnologyType(query->GetText(16));
    }
    row->SetTriggerDescription(query->GetText(17));
    row->SetTriggerId(query->GetInt(18));
    row->SetTriggerLongDescription(query->GetText(19));
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUnit1Type(nullptr);
    } else {
        row->SetUnit1Type(query->GetText(20));
    }
    if (query->ColumnType(21) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUnit2Type(nullptr);
    } else {
        row->SetUnit2Type(query->GetText(21));
    }
    return row;
}

} // namespace GameCore::Definition
