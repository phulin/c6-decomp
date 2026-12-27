#pragma once
#include "GameCore/Definition/AiListMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/Difficulty.hpp"
namespace GameCore::Definition {
inline const char * AiListMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join AiLists as T2 on T2.MaxDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AiListMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * row, const GameCore::Definition::Difficulty * value) {
    row->SetMaxDifficultyReference(value);
}
}
