#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyYieldChangesPropertyBuilder : public CollectionPropertyBuilder<DistrictAdjacencyYieldChangesPropertyBuilder, District_AdjacencyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace GameCore::Definition
