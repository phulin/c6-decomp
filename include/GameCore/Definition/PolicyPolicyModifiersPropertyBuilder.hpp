#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPolicyModifiersPropertyBuilder : public CollectionPropertyBuilder<PolicyPolicyModifiersPropertyBuilder, PolicyModifierReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};

} // namespace GameCore::Definition
