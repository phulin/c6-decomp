#pragma once
#include "GameCore/Definition/ImprovementValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidBuildUnits as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    improvement->SetValidBuildUnits(std::move(validBuildUnits));
}
}
