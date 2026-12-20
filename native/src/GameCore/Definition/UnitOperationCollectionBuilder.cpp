#include "GameCore/Definition/UnitOperationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d410
GameCore::Definition::UnitOperation * UnitOperationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitOperation>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBaseProbability(query->GetInt(1));
    row->SetCategoryInUI(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetDisabledHelp(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetEnemyLevelProbChange(query->GetInt(5));
    row->SetEnemyProbChange(query->GetInt(6));
    row->SetHelp(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetIsHoldCycling(query->GetBool(8));
    row->SetHotkeyId(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetIcon(query->GetText(10));
    row->SetInterfaceMode(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetLevelProbChange(query->GetInt(12));
    row->SetIsOffensive(query->GetBool(13));
    row->SetOperationType(query->GetText(14));
    row->SetPrereqCivic(query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(15));
    row->SetPrereqTech(query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(16));
    row->SetSound(query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(17));
    row->SetTargetDistrict(query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(18));
    row->SetTurns(query->GetInt(19));
    row->SetIsVisibleInUI(query->GetBool(20));
    return row.release();
}

// Linux XP2 RVA 0x221d800
const char * UnitOperationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations";
}

// Linux XP2 RVA 0x221d810
const char * UnitOperationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseProbability, CategoryInUI, Description, DisabledHelp, EnemyLevelProbChange, "
           "EnemyProbChange, Help, HoldCycling, HotkeyId, Icon, InterfaceMode, LevelProbChange, Offensive, "
           "OperationType, PrereqCivic, PrereqTech, Sound, TargetDistrict, Turns, VisibleInUI FROM "
           "UnitOperations ORDER BY rowid";
}

} // namespace GameCore::Definition
