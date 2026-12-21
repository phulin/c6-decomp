#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205770
GameCore::Definition::PolicyModifier * PolicyModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241bb0
    auto* row = new PolicyModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetPolicyType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2205810
const char * PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PolicyModifiers";
}

// Linux XP2 RVA 0x2205820
const char * PolicyModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, PolicyType FROM PolicyModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
