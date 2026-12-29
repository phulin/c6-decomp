#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
namespace GameCore::Definition {
inline const char * UnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitCommands";
}
}
namespace GameCore::Definition {
inline const char * UnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryInUI, CommandType, Description, DisabledHelp, Help, HoldCycling, HotkeyId, "
           "Icon, InterfaceMode, MaxEra, PrereqCivic, PrereqTech, Sound, VisibleInUI FROM UnitCommands ORDER BY "
           "rowid";
}
}
