#include "GameCore/Definition/BuildingYieldsPerEraPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287090
const char * BuildingYieldsPerEraPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldsPerEra as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
