#include <utility>
#include "GameCore/Definition/CivicStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289240
const char * CivicStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingCivics as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.Civic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22892d0
void CivicStartingCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, StartingCivicReferenceCollection && startingCivicCollection) {
    civic->SetStartingCivicCollection(std::move(startingCivicCollection));
}

} // namespace GameCore::Definition
