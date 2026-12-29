#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Feature_AdjacentYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class FeatureAdjacentYieldsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> > {
public:
    // XP2 declaration 0x2292a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2292ad0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};

} // namespace GameCore::Definition
