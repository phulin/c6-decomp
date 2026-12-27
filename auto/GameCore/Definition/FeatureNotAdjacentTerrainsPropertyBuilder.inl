#pragma once
#include "GameCore/Definition/FeatureNotAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
namespace GameCore::Definition {
inline const char * FeatureNotAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_NotAdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void FeatureNotAdjacentTerrainsPropertyBuilder::AssignProperty(Feature * feature, TerrainReferenceCollection && notAdjacentTerrains) {
    feature->SetNotAdjacentTerrains(std::move(notAdjacentTerrains));
}
}
