#pragma once
#include "GameCore/Definition/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
namespace GameCore::Definition {
inline const char * GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresOnOrAdjacentFeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Feature * value) {
    row->SetActionRequiresOnOrAdjacentFeatureTypeReference(value);
}
}
