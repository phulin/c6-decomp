#pragma once
#include "GameCore/Definition/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
namespace GameCore::Definition {
inline const char * GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresMissingBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Building * value) {
    row->SetActionRequiresMissingBuildingTypeReference(value);
}
}
