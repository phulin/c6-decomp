#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Feature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x228f550
    static const char * GetPropertySql();
    // XP2 declaration 0x228f560
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};

} // namespace GameCore::Definition
