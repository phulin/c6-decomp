#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Map/Route/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23205e0
const char * RoutePrereqEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Routes as T2 on T2.PrereqEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320600
void RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route * row, const GameCore::Definition::Era * value) {
    row->SetPrereqEraReference(value);
}

} // namespace GameCore::Definition
