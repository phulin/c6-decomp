#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClassTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
namespace GameCore::Definition {
inline const char * TerrainClassTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join TerrainClass_Terrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join TerrainClasses as T3 on T3.TerrainClassType = T2.TerrainClassType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TerrainClassTerrainsPropertyBuilder::AssignProperty(TerrainClass * terrainClass, TerrainReferenceCollection && terrains) {
    terrainClass->SetTerrains(std::move(terrains));
}
}
