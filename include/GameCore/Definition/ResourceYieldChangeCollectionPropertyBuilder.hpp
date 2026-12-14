#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceYieldChangeCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceYieldChangeCollectionPropertyBuilder, Resource_YieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
};

} // namespace GameCore::Definition
