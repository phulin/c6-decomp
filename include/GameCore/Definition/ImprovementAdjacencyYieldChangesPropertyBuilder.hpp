#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementAdjacencyYieldChangesPropertyBuilder : public CollectionPropertyBuilder<ImprovementAdjacencyYieldChangesPropertyBuilder, Improvement_AdjacencyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace GameCore::Definition
