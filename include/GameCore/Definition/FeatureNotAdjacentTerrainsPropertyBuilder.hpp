#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureNotAdjacentTerrainsPropertyBuilder : public CollectionPropertyBuilder<FeatureNotAdjacentTerrainsPropertyBuilder, TerrainReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
};

} // namespace GameCore::Definition
