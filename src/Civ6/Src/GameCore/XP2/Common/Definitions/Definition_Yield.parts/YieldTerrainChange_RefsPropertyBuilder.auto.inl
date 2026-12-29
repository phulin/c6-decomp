#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldTerrainChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * YieldTerrainChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrain_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void YieldTerrainChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    yield->SetTerrainChange_Refs(std::move(terrainChange_Refs));
}
}
