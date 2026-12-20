#include "GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23209a0
const char * Route_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Route_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23209c0
void Route_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
