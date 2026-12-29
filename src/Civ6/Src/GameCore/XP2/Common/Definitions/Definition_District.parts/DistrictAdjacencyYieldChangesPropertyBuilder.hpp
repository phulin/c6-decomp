#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_Adjacency; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency> > {
public:
    // XP2 declaration 0x228d570
    static const char * GetPropertySql();
    // XP2 declaration 0x228d600
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges);
};

} // namespace GameCore::Definition
