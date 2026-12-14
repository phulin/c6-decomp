#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Map_GreatPersonClassMapSizeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ce0
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference);
};

} // namespace xp2::GameCore::Definition
