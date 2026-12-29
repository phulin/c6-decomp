#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
namespace GameCore::Definition {
inline const char * UnitOperation_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations_XP2";
}
}
namespace GameCore::Definition {
inline const char * UnitOperation_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2Production, IsDisabled, OperationType FROM UnitOperations_XP2 ORDER BY rowid";
}
}
