#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22054c0
Policy* PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Policy>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetIsExplicitUnlock(query->GetBool(2));
    row->SetGovernmentSlotType(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetPolicyType(query->GetText(5));
    row->SetPrereqCivic(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetPrereqTech(query->ColumnType(7) == Database::Null ? nullptr : query->GetText(7));
    row->SetIsRequiresGovernmentUnlock(query->ColumnType(8) == Database::Null ? std::nullopt : std::optional{query->GetBool(8)});
    return row.release();
}

// Linux XP2 RVA 0x22056d0
const char* PolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies";
}

// Linux XP2 RVA 0x22056e0
const char* PolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ExplicitUnlock, GovernmentSlotType, Name, PolicyType, PrereqCivic, "
           "PrereqTech, RequiresGovernmentUnlock FROM Policies ORDER BY rowid";
}

} // namespace GameCore::Definition
