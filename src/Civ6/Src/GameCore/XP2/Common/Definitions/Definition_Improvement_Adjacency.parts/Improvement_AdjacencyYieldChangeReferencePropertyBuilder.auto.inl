#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
namespace GameCore::Definition {
inline const char * Improvement_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 "
           "inner join Improvement_Adjacencies as T2 on T2.YieldChangeId = T1.ID "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * value) {
    row->SetYieldChangeReference(value);
}
}
