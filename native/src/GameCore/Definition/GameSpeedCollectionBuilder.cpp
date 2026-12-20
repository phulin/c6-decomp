#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ce0
const char * GameSpeedCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeeds";
}

// Linux XP2 RVA 0x21f9cf0
const char * GameSpeedCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicUnlockMaxCost, CivicUnlockMinCost, CivicUnlockPerTurnDrop, CostMultiplier, "
           "Description, GameSpeedType, Name FROM GameSpeeds ORDER BY rowid";
}

// Linux XP2 RVA 0x21f9b50
GameSpeed * GameSpeedCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GameSpeed>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicUnlockMaxCost(query->GetInt(1));
    row->SetCivicUnlockMinCost(query->GetInt(2));
    row->SetCivicUnlockPerTurnDrop(query->GetInt(3));
    row->SetCostMultiplier(query->GetInt(4));
    row->SetDescription(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetGameSpeedType(query->GetText(6));
    row->SetName(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    return row.release();
}

} // namespace GameCore::Definition
