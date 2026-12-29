#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class StartBiasFeature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class FeatureStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x22931d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931e0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

} // namespace GameCore::Definition
