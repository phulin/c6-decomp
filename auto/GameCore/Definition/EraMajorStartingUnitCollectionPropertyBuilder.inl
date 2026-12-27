#pragma once
#include "GameCore/Definition/EraMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline const char * EraMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Era * era, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    era->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}
}
