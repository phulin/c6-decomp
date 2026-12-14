#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc360
GreatPersonClass* GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<GreatPersonClass>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionIcon(query->GetText(1));
    row->SetIsAvailableInTimeline(query->GetBool(2));
    row->SetDistrictType(query->GetText(3));
    row->SetIsGenerateDuplicateIndividuals(query->GetBool(4));
    row->SetGreatPersonClassType(query->GetText(5));
    row->SetIconString(query->GetText(6));
    row->SetMaxPlayerInstances(query->ColumnType(7) == Database::Null ? std::nullopt : std::optional{query->GetInt(7)});
    row->SetName(query->GetText(8));
    row->SetPseudoYieldType(query->ColumnType(9) == Database::Null ? nullptr : query->GetText(9));
    row->SetUnitType(query->GetText(10));
    return row.release();
}

// Linux XP2 RVA 0x21fc570
const char* GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonClasses";
}

// Linux XP2 RVA 0x21fc580
const char* GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionIcon, AvailableInTimeline, DistrictType, GenerateDuplicateIndividuals, "
           "GreatPersonClassType, IconString, MaxPlayerInstances, Name, PseudoYieldType, UnitType FROM "
           "GreatPersonClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
