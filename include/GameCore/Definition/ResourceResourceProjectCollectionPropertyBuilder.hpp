#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceResourceProjectCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceResourceProjectCollectionPropertyBuilder, ProjectReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
};

} // namespace GameCore::Definition
