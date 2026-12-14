#include "GameCore/Definition/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_person_individual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296010
const char* GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresOnOrAdjacentFeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296020
void GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::AssignProperty(
    GreatPersonIndividual* row, const Feature* value) {
    row->SetActionRequiresOnOrAdjacentFeatureTypeReference(value);
}

} // namespace GameCore::Definition
