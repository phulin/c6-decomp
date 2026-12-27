#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205af0
GameCore::Definition::Policy_XP1 * Policy_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241c90
    auto* row = new Policy_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(2));
    }
    row->SetPolicyType(query->GetText(3));
    row->SetIsRequiresDarkAge(query->GetBool(4));
    row->SetIsRequiresGoldenAge(query->GetBool(5));
    return row;
}

// Linux XP2 RVA 0x2205c30
const char * Policy_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies_XP1";
}

// Linux XP2 RVA 0x2205c40
const char * Policy_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaximumGameEra, MinimumGameEra, PolicyType, RequiresDarkAge, RequiresGoldenAge FROM "
           "Policies_XP1 ORDER BY rowid";
}

} // namespace GameCore::Definition
