#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribeNameCollectionBuilder.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea5f0
const char * BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeNames";
}

// Linux XP2 RVA 0x21ea600
const char * BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumMilitary, NumScouts, PercentRangedUnits, RaidingBehaviorTree, RaidingBoldness, "
           "ScoutingBehaviorTree, TribeDisplayName, TribeNameType, TribeType, TurnsToWarriorSpawn FROM "
           "BarbarianTribeNames ORDER BY rowid";
}

// Linux XP2 RVA 0x21ea2b0
BarbarianTribeName * BarbarianTribeNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222570
    auto* row = new BarbarianTribeName();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNumMilitary(Optional<int>(nullptr));
    } else {
        row->SetNumMilitary(Optional<int>(query->GetInt(1)));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNumScouts(Optional<int>(nullptr));
    } else {
        row->SetNumScouts(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPercentRangedUnits(Optional<int>(nullptr));
    } else {
        row->SetPercentRangedUnits(Optional<int>(query->GetInt(3)));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRaidingBehaviorTree(nullptr);
    } else {
        row->SetRaidingBehaviorTree(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRaidingBoldness(Optional<int>(nullptr));
    } else {
        row->SetRaidingBoldness(Optional<int>(query->GetInt(5)));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetScoutingBehaviorTree(nullptr);
    } else {
        row->SetScoutingBehaviorTree(query->GetText(6));
    }
    row->SetTribeDisplayName(query->GetText(7));
    row->SetTribeNameType(query->GetText(8));
    row->SetTribeType(query->GetText(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTurnsToWarriorSpawn(Optional<int>(nullptr));
    } else {
        row->SetTurnsToWarriorSpawn(Optional<int>(query->GetInt(10)));
    }
    return row;
}

} // namespace GameCore::Definition
