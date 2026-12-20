#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22058f0
GameCore::Definition::Policy_GovernmentExclusive_XP2 * Policy_GovernmentExclusive_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Policy_GovernmentExclusive_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetPolicyType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x22059d0
const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policy_GovernmentExclusives_XP2";
}

// Linux XP2 RVA 0x22059e0
const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentType, PolicyType FROM Policy_GovernmentExclusives_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
