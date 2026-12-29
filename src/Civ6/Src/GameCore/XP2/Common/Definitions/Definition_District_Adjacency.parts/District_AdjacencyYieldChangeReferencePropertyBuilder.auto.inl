#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
namespace GameCore::Definition {
inline const char * District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 inner join District_Adjacencies as T2 "
           "on T2.YieldChangeId = T1.ID where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * change) {
    row->SetYieldChangeReference(change);
}
}
