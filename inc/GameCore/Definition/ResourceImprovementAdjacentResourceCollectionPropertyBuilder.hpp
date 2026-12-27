#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidAdjacentResource; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceReferenceCollection.hpp"

namespace GameCore::Definition {

class ResourceImprovementAdjacentResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x231fbf0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc00
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
};

} // namespace GameCore::Definition
