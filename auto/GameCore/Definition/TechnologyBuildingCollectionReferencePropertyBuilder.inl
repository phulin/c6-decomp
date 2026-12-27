#pragma once
#include "GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyBuildingCollectionReferencePropertyBuilder::AssignProperty(Technology * technology, BuildingReferenceCollection && buildingCollectionReference) {
    technology->SetBuildingCollectionReference(std::move(buildingCollectionReference));
}
}
