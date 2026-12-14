#include "GameCore/Definition/BoostCivicReferencePropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284380
const char* BoostCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Boosts as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284390
void BoostCivicReferencePropertyBuilder::AssignProperty(
    Boost* row, const Civic* value) {
    row->SetCivicReference(value);
}

} // namespace GameCore::Definition
