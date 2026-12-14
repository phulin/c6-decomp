#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>">> {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};

} // namespace xp2::GameCore::Definition
