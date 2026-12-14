#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ed70
Victory* VictoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Victory>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetCriticalPercentage(query->GetInt(2));
    row->SetDescription(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetIsEnabledByDefault(query->GetBool(4));
    row->SetIcon(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetName(query->GetText(6));
    row->SetIsOneMoreTurn(query->ColumnType(7) == Database::Null ? std::nullopt : std::optional{query->GetBool(7)});
    row->SetRequirementSetId(query->GetText(8));
    row->SetIsRequiresMultipleTeams(query->GetBool(9));
    row->SetVictoryType(query->GetText(10));
    return row.release();
}

// Linux XP2 RVA 0x221ef90
const char* VictoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Victories";
}

// Linux XP2 RVA 0x221efa0
const char* VictoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, CriticalPercentage, Description, EnabledByDefault, Icon, Name, OneMoreTurn, "
           "RequirementSetId, RequiresMultipleTeams, VictoryType FROM Victories ORDER BY rowid";
}

} // namespace GameCore::Definition
