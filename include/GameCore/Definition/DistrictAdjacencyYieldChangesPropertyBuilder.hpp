#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyYieldChangesPropertyBuilder : public CollectionPropertyBuilder<DistrictAdjacencyYieldChangesPropertyBuilder, District_AdjacencyReferenceCollection> {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace GameCore::Definition
