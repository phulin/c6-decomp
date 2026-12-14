#include "Database/Interfaces.hpp"
#include "GameCore/Player/Techs.hpp"
#include <memory>
#include "GameCore/Definition/BoostCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ebb60
Boost* BoostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Boost>();
    // XP2 clears the pointer at +0x160. An unmatched join leaves it null.
    row->technology = Simulation::Research::no_tech;
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoost(query->GetInt(1));
    row->SetBoostClass(query->GetText(2));
    row->SetBoostID(query->GetInt(3));
    row->SetBoostingCivicType(query->ColumnType(4) == Database::Null ? nullptr : query->GetText(4));
    row->SetBoostingTechType(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetBuildingType(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetCivicType(query->ColumnType(7) == Database::Null ? nullptr : query->GetText(7));
    row->SetDistrictType(query->ColumnType(8) == Database::Null ? nullptr : query->GetText(8));
    row->SetGovernmentSlotType(query->ColumnType(9) == Database::Null ? nullptr : query->GetText(9));
    row->SetGovernmentTierType(query->ColumnType(10) == Database::Null ? nullptr : query->GetText(10));
    row->SetImprovementType(query->ColumnType(11) == Database::Null ? nullptr : query->GetText(11));
    row->SetNumItems(query->GetInt(12));
    row->SetRequirementSetId(query->ColumnType(13) == Database::Null ? nullptr : query->GetText(13));
    row->SetIsRequiresResource(query->GetBool(14));
    row->SetResourceType(query->ColumnType(15) == Database::Null ? nullptr : query->GetText(15));
    row->SetTechnologyType(query->ColumnType(16) == Database::Null ? nullptr : query->GetText(16));
    row->SetTriggerDescription(query->GetText(17));
    row->SetTriggerId(query->GetInt(18));
    row->SetTriggerLongDescription(query->GetText(19));
    row->SetUnit1Type(query->ColumnType(20) == Database::Null ? nullptr : query->GetText(20));
    row->SetUnit2Type(query->ColumnType(21) == Database::Null ? nullptr : query->GetText(21));
    return row.release();
}

// Linux XP2 RVA 0x21ebf90
const char* BoostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Boosts";
}

// Linux XP2 RVA 0x21ebfa0
const char* BoostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Boost, BoostClass, BoostID, BoostingCivicType, BoostingTechType, BuildingType, "
           "CivicType, DistrictType, GovernmentSlotType, GovernmentTierType, ImprovementType, NumItems, "
           "RequirementSetId, RequiresResource, ResourceType, TechnologyType, TriggerDescription, TriggerId, "
           "TriggerLongDescription, Unit1Type, Unit2Type FROM Boosts ORDER BY rowid";
}

} // namespace GameCore::Definition
