#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "GameCore/Definition/Defeat.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f00
const char * DefeatCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Defeats";
}

// Linux XP2 RVA 0x21f1f10
const char * DefeatCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, DefeatType, EnabledByDefault, Global, Name, OneMoreTurn, RequirementSetId FROM "
           "Defeats ORDER BY rowid";
}

// Linux XP2 RVA 0x21f1d70
Defeat * DefeatCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b5c0
    auto* row = new Defeat();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetDefeatType(query->GetText(2));
    row->SetIsEnabledByDefault(query->GetBool(3));
    row->SetIsGlobal(query->GetBool(4));
    row->SetName(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsOneMoreTurn(Optional<bool>(nullptr));
    } else {
        row->SetIsOneMoreTurn(Optional<bool>(query->GetBool(6)));
    }
    row->SetRequirementSetId(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition
