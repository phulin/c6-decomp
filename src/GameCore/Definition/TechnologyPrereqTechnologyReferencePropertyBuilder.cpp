#include "GameCore/Definition/TechnologyPrereqTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23227b0
const char * TechnologyPrereqTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyPrereqs as T2 on T2.Technology = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23227c0
void TechnologyPrereqTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

} // namespace GameCore::Definition
