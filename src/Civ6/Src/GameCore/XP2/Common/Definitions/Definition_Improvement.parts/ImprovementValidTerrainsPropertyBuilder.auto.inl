#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
namespace GameCore::Definition {
inline const char * ImprovementValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidTerrainsPropertyBuilder::AssignProperty(Improvement * improvement, TerrainReferenceCollection && validTerrains) {
    improvement->SetValidTerrains(std::move(validTerrains));
}
}
