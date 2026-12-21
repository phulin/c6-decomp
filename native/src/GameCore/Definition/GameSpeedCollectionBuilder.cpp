#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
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
    // Linux XP2 RVA 0x22350a0
    auto* row = new GameSpeed();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicUnlockMaxCost(query->GetInt(1));
    row->SetCivicUnlockMinCost(query->GetInt(2));
    row->SetCivicUnlockPerTurnDrop(query->GetInt(3));
    row->SetCostMultiplier(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(5));
    }
    row->SetGameSpeedType(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(7));
    }
    return row;
}

} // namespace GameCore::Definition
