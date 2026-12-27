#pragma once
#include "GameCore/Definition/BoostBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BoostBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Boosts as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}
}
