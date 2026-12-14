#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceHarvestsPropertyBuilder : public CollectionPropertyBuilder<ResourceHarvestsPropertyBuilder, Resource_HarvestReferenceCollection> {
public:
    // XP2 declaration 0x231f870
    static const char * GetPropertySql();
    // XP2 declaration 0x231f900
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
};

} // namespace GameCore::Definition
