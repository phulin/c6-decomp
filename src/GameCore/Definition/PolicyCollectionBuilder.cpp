#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22056d0
const char * PolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies";
}

// Linux XP2 RVA 0x22056e0
const char * PolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ExplicitUnlock, GovernmentSlotType, Name, PolicyType, PrereqCivic, "
           "PrereqTech, RequiresGovernmentUnlock FROM Policies ORDER BY rowid";
}

// Linux XP2 RVA 0x22054c0
Policy * PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241660
    auto* row = new Policy();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsExplicitUnlock(query->GetBool(2));
    row->SetGovernmentSlotType(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetPolicyType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(7));
    }
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsRequiresGovernmentUnlock(Optional<bool>(nullptr));
    } else {
        row->SetIsRequiresGovernmentUnlock(Optional<bool>(query->GetBool(8)));
    }
    return row;
}

} // namespace GameCore::Definition
