#include <utility>
#include "GameCore/Definition/EraStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2291dd0
const char * EraStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291e60
void EraStartingGovernmentCollectionPropertyBuilder::AssignProperty(Era * era, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    era->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}

} // namespace GameCore::Definition
