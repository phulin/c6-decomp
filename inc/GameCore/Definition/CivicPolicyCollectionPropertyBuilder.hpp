#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Policy; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/PolicyReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
public:
    // XP2 declaration 0x2288ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288be0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
