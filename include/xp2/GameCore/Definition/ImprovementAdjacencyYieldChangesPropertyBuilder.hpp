#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>">> {
public:
    // XP2 declaration 0x2296c70
    static const char * GetPropertySql();
    // XP2 declaration 0x2296d20
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace xp2::GameCore::Definition
