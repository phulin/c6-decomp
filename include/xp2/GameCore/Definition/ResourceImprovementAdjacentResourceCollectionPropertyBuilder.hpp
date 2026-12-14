#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourceImprovementAdjacentResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>">> {
public:
    // XP2 declaration 0x231fbf0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc00
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
};

} // namespace xp2::GameCore::Definition
