#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitOperationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d410
GameCore::Definition::UnitOperation * UnitOperationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275be0
    auto* row = new UnitOperation();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBaseProbability(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryInUI(nullptr);
    } else {
        row->SetCategoryInUI(query->GetText(2));
    }
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDisabledHelp(nullptr);
    } else {
        row->SetDisabledHelp(query->GetText(4));
    }
    row->SetEnemyLevelProbChange(query->GetInt(5));
    row->SetEnemyProbChange(query->GetInt(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHelp(nullptr);
    } else {
        row->SetHelp(query->GetText(7));
    }
    row->SetIsHoldCycling(query->GetBool(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHotkeyId(nullptr);
    } else {
        row->SetHotkeyId(query->GetText(9));
    }
    row->SetIcon(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInterfaceMode(nullptr);
    } else {
        row->SetInterfaceMode(query->GetText(11));
    }
    row->SetLevelProbChange(query->GetInt(12));
    row->SetIsOffensive(query->GetBool(13));
    row->SetOperationType(query->GetText(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(16));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(17));
    }
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetDistrict(nullptr);
    } else {
        row->SetTargetDistrict(query->GetText(18));
    }
    row->SetTurns(query->GetInt(19));
    row->SetIsVisibleInUI(query->GetBool(20));
    return row;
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
