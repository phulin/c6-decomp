#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public CollectionPropertyBuilder<DistrictAdjacencyAppealYieldChangesPropertyBuilder, Adjacent_AppealYieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};

} // namespace GameCore::Definition
