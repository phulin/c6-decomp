#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictAdjacencyYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_Adjacencies as T1 inner join Districts as T2 "
           "on T2.DistrictType = T1.DistrictType where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictAdjacencyYieldChangesPropertyBuilder::AssignProperty(District * district, District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    district->SetAdjacencyYieldChanges(std::move(adjacencyYieldChanges));
}
}
