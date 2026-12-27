#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Policy; }
namespace GameCore::Definition { class PolicyModifier; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/PolicyModifierReferenceCollection.hpp"

namespace GameCore::Definition {

class PolicyPolicyModifiersPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> > {
public:
    // XP2 declaration 0x229a720
    static const char * GetPropertySql();
    // XP2 declaration 0x229a7d0
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};

} // namespace GameCore::Definition
