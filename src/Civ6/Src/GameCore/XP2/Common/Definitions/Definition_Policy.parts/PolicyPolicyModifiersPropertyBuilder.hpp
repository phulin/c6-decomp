#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Policy; }
namespace GameCore::Definition { class PolicyModifier; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class PolicyPolicyModifiersPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> > {
public:
    // XP2 declaration 0x229a720
    static const char * GetPropertySql();
    // XP2 declaration 0x229a7d0
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};

} // namespace GameCore::Definition
