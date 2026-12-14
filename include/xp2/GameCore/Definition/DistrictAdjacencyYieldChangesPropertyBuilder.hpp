#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>">> {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace xp2::GameCore::Definition
