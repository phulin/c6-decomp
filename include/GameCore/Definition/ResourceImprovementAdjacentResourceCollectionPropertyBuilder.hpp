#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceImprovementAdjacentResourceCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceImprovementAdjacentResourceCollectionPropertyBuilder, Improvement_ValidAdjacentResourceReferenceCollection> {
public:
    // XP2 declaration 0x231fbf0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc00
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
};

} // namespace GameCore::Definition
