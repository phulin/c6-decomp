#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea2b0
BarbarianTribeName* BarbarianTribeNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<BarbarianTribeName>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumMilitary(query->ColumnType(1) == Database::Null ? std::nullopt : std::optional{query->GetInt(1)});
    row->SetNumScouts(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetInt(2)});
    row->SetPercentRangedUnits(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetRaidingBehaviorTree(query->ColumnType(4) == Database::Null ? nullptr : query->GetText(4));
    row->SetRaidingBoldness(query->ColumnType(5) == Database::Null ? std::nullopt : std::optional{query->GetInt(5)});
    row->SetScoutingBehaviorTree(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetTribeDisplayName(query->GetText(7));
    row->SetTribeNameType(query->GetText(8));
    row->SetTribeType(query->GetText(9));
    row->SetTurnsToWarriorSpawn(query->ColumnType(10) == Database::Null ? std::nullopt : std::optional{query->GetInt(10)});
    return row.release();
}

// Linux XP2 RVA 0x21ea5f0
const char* BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeNames";
}

// Linux XP2 RVA 0x21ea600
const char* BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumMilitary, NumScouts, PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, "
           "ScoutingBehaviorTree, TribeDisplayName, TribeNameType, TribeType, TurnsToWarriorSpawn FROM "
           "BarbarianTribeNames ORDER BY rowid";
}

} // namespace GameCore::Definition
