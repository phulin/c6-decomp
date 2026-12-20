#include "GameCore/Definition/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324370
const char * UnitMandatoryObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Units as T2 on T2.MandatoryObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324380
void UnitMandatoryObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Technology * value) {
    row->SetMandatoryObsoleteTechReference(value);
}

} // namespace GameCore::Definition
