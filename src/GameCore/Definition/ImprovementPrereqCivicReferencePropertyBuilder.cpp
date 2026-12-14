#include "GameCore/Definition/ImprovementPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297710
const char* ImprovementPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvements as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2297720
void ImprovementPrereqCivicReferencePropertyBuilder::AssignProperty(
    Improvement* row, const Civic* value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
