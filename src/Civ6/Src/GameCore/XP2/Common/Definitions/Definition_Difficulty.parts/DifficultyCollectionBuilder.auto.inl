#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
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
