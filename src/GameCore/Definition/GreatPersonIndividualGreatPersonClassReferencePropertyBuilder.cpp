#include "GameCore/Definition/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296070
const char * GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296080
void GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

} // namespace GameCore::Definition
