#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Policy; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/PolicyReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
public:
    // XP2 declaration 0x2322370
    static const char * GetPropertySql();
    // XP2 declaration 0x2322380
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
