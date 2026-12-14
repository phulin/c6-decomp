#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public CollectionPropertyBuilder<DistrictAdjacencyAppealYieldChangesPropertyBuilder, Adjacent_AppealYieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};

} // namespace GameCore::Definition
