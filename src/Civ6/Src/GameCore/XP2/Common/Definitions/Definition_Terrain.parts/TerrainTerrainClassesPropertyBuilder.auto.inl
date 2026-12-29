#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/TerrainTerrainClassesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
namespace GameCore::Definition {
inline const char * TerrainTerrainClassesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TerrainClasses as T1 "
           "inner join TerrainClass_Terrains as T2 on T2.TerrainClassType = T1.TerrainClassType "
           "inner join Terrains as T3 on T3.TerrainType = T2.TerrainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TerrainTerrainClassesPropertyBuilder::AssignProperty(Terrain * terrain, TerrainClassReferenceCollection && terrainClasses) {
    terrain->SetTerrainClasses(std::move(terrainClasses));
}
}
