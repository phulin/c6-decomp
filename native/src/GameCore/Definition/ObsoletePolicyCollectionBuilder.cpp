#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204f60
GameCore::Definition::ObsoletePolicy * ObsoletePolicyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241210
    auto* row = new ObsoletePolicy();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoletePolicy(nullptr);
    } else {
        row->SetObsoletePolicy(query->GetText(1));
    }
    row->SetPolicyType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiresAvailableGreatPersonClass(nullptr);
    } else {
        row->SetRequiresAvailableGreatPersonClass(query->GetText(3));
    }
    return row;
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
