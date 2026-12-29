#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
namespace GameCore::Definition {
inline const char * AllowedMoveCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AllowedMoves";
}
}
namespace GameCore::Definition {
inline const char * AllowedMoveCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowedMoveType, IsHomeland, IsTactical, Value FROM AllowedMoves ORDER BY rowid";
}
}
