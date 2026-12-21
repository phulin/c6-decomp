#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyTextCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyText.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f77f0
GameCore::Definition::EmergencyText * EmergencyTextCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231fb0
    auto* row = new EmergencyText();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescriptionShorter(nullptr);
    } else {
        row->SetDescriptionShorter(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraEffects(nullptr);
    } else {
        row->SetExtraEffects(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraFailureRewards(nullptr);
    } else {
        row->SetExtraFailureRewards(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraRewards(nullptr);
    } else {
        row->SetExtraRewards(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFlavor(nullptr);
    } else {
        row->SetFlavor(query->GetText(6));
    }
    row->SetType(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x21f79f0
const char * EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyTexts";
}

// Linux XP2 RVA 0x21f7a00
const char * EmergencyTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DescriptionShorter, ExtraEffects, ExtraFailureRewards, ExtraRewards, "
           "Flavor, Type FROM EmergencyTexts ORDER BY rowid";
}

} // namespace GameCore::Definition
