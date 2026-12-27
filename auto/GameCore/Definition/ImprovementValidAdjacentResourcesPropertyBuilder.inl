#pragma once
#include "GameCore/Definition/ImprovementValidAdjacentResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * ImprovementValidAdjacentResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidAdjacentResourcesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    improvement->SetValidAdjacentResources(std::move(validAdjacentResources));
}
}
