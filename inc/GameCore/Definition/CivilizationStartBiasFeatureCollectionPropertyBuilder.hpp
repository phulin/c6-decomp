#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasFeature; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartBiasFeatureReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x228a180
    static const char * GetPropertySql();
    // XP2 declaration 0x228a210
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

} // namespace GameCore::Definition
