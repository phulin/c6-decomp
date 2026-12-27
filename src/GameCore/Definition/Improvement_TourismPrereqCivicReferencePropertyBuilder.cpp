#include "GameCore/Definition/Improvement_TourismPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298be0
const char * Improvement_TourismPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_Tourism as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298bf0
void Improvement_TourismPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
