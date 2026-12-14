#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceImprovementAdjacentResourceCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceImprovementAdjacentResourceCollectionPropertyBuilder, Improvement_ValidAdjacentResourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
};

} // namespace GameCore::Definition
