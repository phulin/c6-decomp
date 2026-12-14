#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClassMapSizeReferencePropertyBuilder : public ScalerPropertyBuilder<Map_GreatPersonClassMapSizeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference);
};

} // namespace GameCore::Definition
