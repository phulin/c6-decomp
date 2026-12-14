#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPolicyModifiersPropertyBuilder : public CollectionPropertyBuilder<PolicyPolicyModifiersPropertyBuilder, PolicyModifierReferenceCollection> {
public:
    // XP2 declaration 0x229a720
    static const char * GetPropertySql();
    // XP2 declaration 0x229a7d0
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};

} // namespace GameCore::Definition
