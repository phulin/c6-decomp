#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceValidTerrainsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * ResourceValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Resource_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Resources as T3 on T3.ResourceType = T2.ResourceType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceValidTerrainsPropertyBuilder::AssignProperty(Resource * resource, TerrainReferenceCollection && validTerrains) {
    resource->SetValidTerrains(std::move(validTerrains));
}
}
