#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/VictoryCollectionBuilder.hpp"
#include "GameCore/Definition/Victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ef90
const char * VictoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Victories";
}

// Linux XP2 RVA 0x221efa0
const char * VictoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, CriticalPercentage, Description, EnabledByDefault, Icon, Name, OneMoreTurn, "
           "RequirementSetId, RequiresMultipleTeams, VictoryType FROM Victories ORDER BY rowid";
}

// Linux XP2 RVA 0x221ed70
Victory * VictoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277620
    auto* row = new Victory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetCriticalPercentage(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    row->SetIsEnabledByDefault(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIcon(nullptr);
    } else {
        row->SetIcon(query->GetText(5));
    }
    row->SetName(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsOneMoreTurn(Optional<bool>(nullptr));
    } else {
        row->SetIsOneMoreTurn(Optional<bool>(query->GetBool(7)));
    }
    row->SetRequirementSetId(query->GetText(8));
    row->SetIsRequiresMultipleTeams(query->GetBool(9));
    row->SetVictoryType(query->GetText(10));
    return row;
}

} // namespace GameCore::Definition
