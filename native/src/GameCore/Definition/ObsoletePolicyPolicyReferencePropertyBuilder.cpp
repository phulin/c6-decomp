#include "GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/Policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a6c0
const char * ObsoletePolicyPolicyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join ObsoletePolicies as T2 on T2.PolicyType = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a6d0
void ObsoletePolicyPolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::Policy * value) {
    row->SetPolicyReference(value);
}

} // namespace GameCore::Definition
