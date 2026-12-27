#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/FeatureReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictRequiredFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictRequiredFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x228f550
    static const char * GetPropertySql();
    // XP2 declaration 0x228f560
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures);
};

} // namespace GameCore::Definition
