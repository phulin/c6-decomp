#include "GameCore/Definition/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/technology_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322780
const char* TechnologyPrereqPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyPrereqs as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2322790
void TechnologyPrereqPrereqTechReferencePropertyBuilder::AssignProperty(
    TechnologyPrereq* row, const Technology* value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
