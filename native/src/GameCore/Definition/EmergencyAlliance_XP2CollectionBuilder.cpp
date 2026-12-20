#include "GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f63d0
GameCore::Definition::EmergencyAlliance_XP2 * EmergencyAlliance_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<EmergencyAlliance_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEmergencyType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsHostile(query->GetBool(2));
    row->SetIsNoCongress(query->GetBool(3));
    row->SetIsNoTarget(query->GetBool(4));
    row->SetUIBackgroundPrefix(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetUIType(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    return row.release();
}

// Linux XP2 RVA 0x21f6560
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Emergencies_XP2";
}

// Linux XP2 RVA 0x21f6570
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EmergencyType, Hostile, NoCongress, NoTarget, UIBackgroundPrefix, UIType FROM "
           "Emergencies_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
