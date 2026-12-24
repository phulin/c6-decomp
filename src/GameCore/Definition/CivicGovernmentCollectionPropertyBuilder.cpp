#include <utility>
#include "GameCore/Definition/CivicGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288440
const char * CivicGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22884d0
void CivicGovernmentCollectionPropertyBuilder::AssignProperty(Civic * civic, GovernmentReferenceCollection && governmentCollection) {
    civic->SetGovernmentCollection(std::move(governmentCollection));
}

} // namespace GameCore::Definition
