#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceYieldChangeCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceYieldChangeCollectionPropertyBuilder, Resource_YieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x23200f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320180
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
};

} // namespace GameCore::Definition
