#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join District_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictValidTerrainsPropertyBuilder::AssignProperty(District * district, TerrainReferenceCollection && validTerrains) {
    district->SetValidTerrains(std::move(validTerrains));
}
}
