#pragma once
#include "GameCore/Definition/ImprovementValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * ImprovementValidResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidResourcesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidResourceReferenceCollection && validResources) {
    improvement->SetValidResources(std::move(validResources));
}
}
