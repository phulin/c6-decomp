#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/EmergencyText.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f77f0
EmergencyText* EmergencyTextCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<EmergencyText>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetDescriptionShorter(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetExtraEffects(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetExtraFailureRewards(query->ColumnType(4) == Database::Null ? nullptr : query->GetText(4));
    row->SetExtraRewards(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetFlavor(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetType(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x21f79f0
const char* EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyTexts";
}

// Linux XP2 RVA 0x21f7a00
const char* EmergencyTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DescriptionShorter, ExtraEffects, ExtraFailureRewards, ExtraRewards, "
           "Flavor, Type FROM EmergencyTexts ORDER BY rowid";
}

} // namespace GameCore::Definition
