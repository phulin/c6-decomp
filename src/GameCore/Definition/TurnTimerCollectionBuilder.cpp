#include "GameCore/Definition/TurnTimerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TurnTimer.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ad20
GameCore::Definition::TurnTimer * TurnTimerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273220
    auto* row = new TurnTimer();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetName(query->GetText(2));
    row->SetTurnTimerType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221ade0
const char * TurnTimerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnTimers";
}

// Linux XP2 RVA 0x221adf0
const char * TurnTimerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, TurnTimerType FROM TurnTimers ORDER BY rowid";
}

} // namespace GameCore::Definition
