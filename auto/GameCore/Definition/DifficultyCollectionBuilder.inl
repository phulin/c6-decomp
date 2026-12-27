#pragma once
#include "GameCore/Definition/DifficultyCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DifficultyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Difficulties";
}
}
namespace GameCore::Definition {
inline const char * DifficultyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyType, Name FROM Difficulties ORDER BY rowid";
}
}
