#include "GameCore/Definition/CivicPrereqCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288ec0
const char * CivicPrereqCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivicPrereqs as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.Civic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288f50
void CivicPrereqCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection) {
    civic->SetPrereqCivicCollection(std::move(prereqCivicCollection));
}

} // namespace GameCore::Definition
