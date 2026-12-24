#include "GameCore/Definition/DistrictPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ee50
const char * DistrictPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Districts as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228ee60
void DistrictPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
