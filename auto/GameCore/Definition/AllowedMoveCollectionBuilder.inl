#pragma once
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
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
