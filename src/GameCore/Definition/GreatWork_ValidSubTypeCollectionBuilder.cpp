#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe1a0
GameCore::Definition::GreatWork_ValidSubType * GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22393d0
    auto* row = new GreatWork_ValidSubType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fe240
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_ValidSubTypes";
}

// Linux XP2 RVA 0x21fe250
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkObjectType, GreatWorkSlotType FROM GreatWork_ValidSubTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
