#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.parts/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
namespace GameCore::Definition {
inline const char * AiListMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join AiLists as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AiListMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * row, const GameCore::Definition::Difficulty * value) {
    row->SetMinDifficultyReference(value);
}
}
