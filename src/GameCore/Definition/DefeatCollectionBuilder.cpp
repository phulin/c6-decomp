#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/defeat.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1d70
Defeat* DefeatCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Defeat>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetDefeatType(query->GetText(2));
    row->SetIsEnabledByDefault(query->GetBool(3));
    row->SetIsGlobal(query->GetBool(4));
    row->SetName(query->GetText(5));
    row->SetIsOneMoreTurn(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetBool(6)});
    row->SetRequirementSetId(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x21f1f00
const char* DefeatCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Defeats";
}

// Linux XP2 RVA 0x21f1f10
const char* DefeatCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, DefeatType, EnabledByDefault, Global, Name, OneMoreTurn, RequirementSetId FROM "
           "Defeats ORDER BY rowid";
}

} // namespace GameCore::Definition
