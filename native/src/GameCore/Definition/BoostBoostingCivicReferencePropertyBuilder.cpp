#include "GameCore/Definition/BoostBoostingCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284230
const char * BoostBoostingCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Boosts as T2 on T2.BoostingCivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284270
void BoostBoostingCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Civic * value) {
    row->SetBoostingCivicReference(value);
}

} // namespace GameCore::Definition
