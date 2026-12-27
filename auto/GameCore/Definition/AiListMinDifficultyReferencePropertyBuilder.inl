#pragma once
#include "GameCore/Definition/AiListMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/Difficulty.hpp"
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
