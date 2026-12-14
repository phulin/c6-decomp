#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureValidTerrainsPropertyBuilder : public CollectionPropertyBuilder<FeatureValidTerrainsPropertyBuilder, TerrainReferenceCollection> {
public:
    // XP2 declaration 0x2293580
    static const char * GetPropertySql();
    // XP2 declaration 0x2293590
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

} // namespace GameCore::Definition
