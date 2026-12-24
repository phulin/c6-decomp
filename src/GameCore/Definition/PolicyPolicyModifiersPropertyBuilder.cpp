#include <utility>
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a720
const char * PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from PolicyModifiers as T1 "
           "inner join Policies as T2 on T2.PolicyType = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a7d0
void PolicyPolicyModifiersPropertyBuilder::AssignProperty(Policy * policy, PolicyModifierReferenceCollection && policyModifiers) {
    policy->SetPolicyModifiers(std::move(policyModifiers));
}

} // namespace GameCore::Definition
