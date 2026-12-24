#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitCommandCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221cca0
GameCore::Definition::UnitCommand * UnitCommandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22757f0
    auto* row = new UnitCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryInUI(nullptr);
    } else {
        row->SetCategoryInUI(query->GetText(1));
    }
    row->SetCommandType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDisabledHelp(nullptr);
    } else {
        row->SetDisabledHelp(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHelp(nullptr);
    } else {
        row->SetHelp(query->GetText(5));
    }
    row->SetIsHoldCycling(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHotkeyId(nullptr);
    } else {
        row->SetHotkeyId(query->GetText(7));
    }
    row->SetIcon(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInterfaceMode(nullptr);
    } else {
        row->SetInterfaceMode(query->GetText(9));
    }
    row->SetMaxEra(query->GetInt(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(13));
    }
    row->SetIsVisibleInUI(query->GetBool(14));
    return row;
}

// Linux XP2 RVA 0x221cfc0
const char * UnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitCommands";
}

// Linux XP2 RVA 0x221cfd0
const char * UnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryInUI, CommandType, Description, DisabledHelp, Help, HoldCycling, HotkeyId, "
           "Icon, InterfaceMode, MaxEra, PrereqCivic, PrereqTech, Sound, VisibleInUI FROM UnitCommands ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
