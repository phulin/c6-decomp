#include "GameCore/Definition/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22880c0
const char * CivicBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
