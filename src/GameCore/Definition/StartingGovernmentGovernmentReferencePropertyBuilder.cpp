#include "GameCore/Definition/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321300
const char * StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join StartingGovernments as T2 on T2.Government = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321310
void StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * row, const GameCore::Definition::Government * value) {
    row->SetGovernmentReference(value);
}

} // namespace GameCore::Definition
