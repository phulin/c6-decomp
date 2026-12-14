#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceHarvestsPropertyBuilder : public CollectionPropertyBuilder<ResourceHarvestsPropertyBuilder, Resource_HarvestReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
};

} // namespace GameCore::Definition
