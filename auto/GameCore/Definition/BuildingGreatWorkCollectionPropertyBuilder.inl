#pragma once
#include "GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatWorks as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(Building * building, Building_GreatWorkReferenceCollection && greatWorkCollection) {
    building->SetGreatWorkCollection(std::move(greatWorkCollection));
}
}
