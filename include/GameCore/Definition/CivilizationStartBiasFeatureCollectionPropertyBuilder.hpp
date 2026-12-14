#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasFeatureCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationStartBiasFeatureCollectionPropertyBuilder, StartBiasFeatureReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

} // namespace GameCore::Definition
