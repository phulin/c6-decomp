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
    auto row = std::make_unique<Policy>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsExplicitUnlock(query->GetBool(2));
    row->SetGovernmentSlotType(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetPolicyType(query->GetText(5));
    row->SetPrereqCivic(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetPrereqTech(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetIsRequiresGovernmentUnlock(query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL ? Optional<bool>(nullptr) : Optional<bool>(query->GetBool(8)));
    return row.release();
}

} // namespace GameCore::Definition
