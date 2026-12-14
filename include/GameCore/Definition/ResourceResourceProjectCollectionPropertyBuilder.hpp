#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceResourceProjectCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceResourceProjectCollectionPropertyBuilder, ProjectReferenceCollection> {
public:
    // XP2 declaration 0x231fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcc0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
};

} // namespace GameCore::Definition
