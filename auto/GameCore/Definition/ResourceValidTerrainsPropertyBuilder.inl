#pragma once
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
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
