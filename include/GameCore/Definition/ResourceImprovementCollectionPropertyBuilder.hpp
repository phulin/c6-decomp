#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceImprovementCollectionPropertyBuilder, Improvement_ValidResourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
