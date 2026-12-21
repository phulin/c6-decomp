#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6690
GameCore::Definition::EmergencyBuff * EmergencyBuffCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231980
    auto* row = new EmergencyBuff();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetEmergencyType(query->GetText(2));
    row->SetModifierID(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f6770
const char * EmergencyBuffCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyBuffs";
}

// Linux XP2 RVA 0x21f6780
const char * EmergencyBuffCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, EmergencyType, ModifierID FROM EmergencyBuffs ORDER BY rowid";
}

} // namespace GameCore::Definition
