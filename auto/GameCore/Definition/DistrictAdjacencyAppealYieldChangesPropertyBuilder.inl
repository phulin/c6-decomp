#pragma once
#include "GameCore/Definition/DistrictAdjacencyAppealYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictAdjacencyAppealYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacent_AppealYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictAdjacencyAppealYieldChangesPropertyBuilder::AssignProperty(District * district, Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    district->SetAdjacencyAppealYieldChanges(std::move(adjacencyAppealYieldChanges));
}
}
