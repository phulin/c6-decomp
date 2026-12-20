#include <utility>
#include "GameCore/Definition/CivicObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288b70
const char * CivicObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.ObsoleteCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288b80
void CivicObsoleteCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, UnitReferenceCollection && obsoleteCivicCollection) {
    civic->SetObsoleteCivicCollection(std::move(obsoleteCivicCollection));
}

} // namespace GameCore::Definition
