#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<ResourceImprovementCollectionPropertyBuilder, Improvement_ValidResourceReferenceCollection> {
public:
    // XP2 declaration 0x231fc20
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc30
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
