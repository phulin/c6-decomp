#include "GameCore/Definition/UnitCommandCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221cca0
GameCore::Definition::UnitCommand * UnitCommandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitCommand>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCategoryInUI(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetCommandType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetDisabledHelp(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetHelp(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetIsHoldCycling(query->GetBool(6));
    row->SetHotkeyId(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetIcon(query->GetText(8));
    row->SetInterfaceMode(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetMaxEra(query->GetInt(10));
    row->SetPrereqCivic(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetPrereqTech(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetSound(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(13));
    row->SetIsVisibleInUI(query->GetBool(14));
    return row.release();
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
