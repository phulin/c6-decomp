#include "GameCore/Definition/EmergencyBuffCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/emergency_buff.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6690
EmergencyBuff* EmergencyBuffCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<EmergencyBuff>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetEmergencyType(query->GetText(2));
    row->SetModifierID(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21f6770
const char* EmergencyBuffCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyBuffs";
}

// Linux XP2 RVA 0x21f6780
const char* EmergencyBuffCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, EmergencyType, ModifierID FROM EmergencyBuffs ORDER BY rowid";
}

} // namespace GameCore::Definition
