#include <utility>
#include "GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294da0
const char * GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.Government "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2294db0
void GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(Government * government, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    government->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}

} // namespace GameCore::Definition
