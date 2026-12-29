#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Building_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingValidTerrainsPropertyBuilder::AssignProperty(Building * building, TerrainReferenceCollection && validTerrains) {
    building->SetValidTerrains(std::move(validTerrains));
}
}
