#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204f60
GameCore::Definition::ObsoletePolicy * ObsoletePolicyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<ObsoletePolicy>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetObsoletePolicy(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetPolicyType(query->GetText(2));
    row->SetRequiresAvailableGreatPersonClass(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2205060
const char * ObsoletePolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ObsoletePolicies";
}

// Linux XP2 RVA 0x2205070
const char * ObsoletePolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ObsoletePolicy, PolicyType, RequiresAvailableGreatPersonClass FROM ObsoletePolicies "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
