#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Adjacent_AppealYieldChange; }
namespace GameCore::Definition { class District; }

#include "GameCore/Definition/Adjacent_AppealYieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictAdjacencyAppealYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyAppealYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange> > {
public:
    // XP2 declaration 0x228d1e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228d290
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges);
};

} // namespace GameCore::Definition
