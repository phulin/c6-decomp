#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class FeatureAdjacentFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x22929e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22929f0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
};

} // namespace GameCore::Definition
