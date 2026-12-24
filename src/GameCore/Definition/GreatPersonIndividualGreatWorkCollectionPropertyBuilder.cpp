#include <utility>
#include "GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22960a0
const char * GreatPersonIndividualGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorks as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2296130
void GreatPersonIndividualGreatWorkCollectionPropertyBuilder::AssignProperty(GreatPersonIndividual * greatPersonIndividual, GreatWorkReferenceCollection && greatWorkCollection) {
    greatPersonIndividual->SetGreatWorkCollection(std::move(greatWorkCollection));
}

} // namespace GameCore::Definition
