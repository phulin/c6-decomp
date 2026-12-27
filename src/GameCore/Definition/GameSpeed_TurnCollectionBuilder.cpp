#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ff0
GameCore::Definition::GameSpeed_Turn * GameSpeed_TurnCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235630
    auto* row = new GameSpeed_Turn();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameSpeedType(query->GetText(1));
    row->SetMonthIncrement(query->GetInt(2));
    row->SetTurnsPerIncrement(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21fa0b0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Turns";
}

// Linux XP2 RVA 0x21fa0c0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameSpeedType, MonthIncrement, TurnsPerIncrement FROM GameSpeed_Turns ORDER BY rowid";
}

} // namespace GameCore::Definition
