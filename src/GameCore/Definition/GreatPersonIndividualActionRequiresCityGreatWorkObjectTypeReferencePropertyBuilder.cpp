#include "GameCore/Definition/GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295f60
const char * GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.ActionRequiresCityGreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295f90
void GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetActionRequiresCityGreatWorkObjectTypeReference(value);
}

} // namespace GameCore::Definition
