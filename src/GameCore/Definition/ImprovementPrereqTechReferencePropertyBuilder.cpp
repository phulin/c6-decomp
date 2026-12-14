#include "GameCore/Definition/ImprovementPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297740
const char* ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvements as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2297750
void ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(
    Improvement* row, const Technology* value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
