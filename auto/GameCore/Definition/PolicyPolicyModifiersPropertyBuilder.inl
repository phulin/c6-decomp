#pragma once
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
namespace GameCore::Definition {
inline const char * PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PolicyModifiers as T1 "
           "inner join Policies as T2 on T2.PolicyType = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void PolicyPolicyModifiersPropertyBuilder::AssignProperty(Policy * policy, PolicyModifierReferenceCollection && policyModifiers) {
    policy->SetPolicyModifiers(std::move(policyModifiers));
}
}
