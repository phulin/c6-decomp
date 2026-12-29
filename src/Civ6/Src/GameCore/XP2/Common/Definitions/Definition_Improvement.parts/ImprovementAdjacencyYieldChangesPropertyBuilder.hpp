#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_Adjacency; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ImprovementAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> > {
public:
    // XP2 declaration 0x2296c70
    static const char * GetPropertySql();
    // XP2 declaration 0x2296d20
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace GameCore::Definition
