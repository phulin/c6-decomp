#pragma once
#include "GameCore/Definition/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentTerrains as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    improvement->SetValidAdjacentTerrains(std::move(validAdjacentTerrains));
}
}
