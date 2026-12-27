#pragma once
#include "GameCore/Definition/BuildingReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.CivUniqueBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingReplacesCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReplaceReferenceCollection && replacesCollection) {
    building->SetReplacesCollection(std::move(replacesCollection));
}
}
