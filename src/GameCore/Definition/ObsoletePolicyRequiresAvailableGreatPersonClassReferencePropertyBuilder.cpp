#include "GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a6f0
const char * ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join ObsoletePolicies as T2 on T2.RequiresAvailableGreatPersonClass = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a700
void ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetRequiresAvailableGreatPersonClassReference(value);
}

} // namespace GameCore::Definition
