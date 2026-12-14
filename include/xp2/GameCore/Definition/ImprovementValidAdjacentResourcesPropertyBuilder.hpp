#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementValidAdjacentResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>">> {
public:
    // XP2 declaration 0x22977d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297860
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
};

} // namespace xp2::GameCore::Definition
