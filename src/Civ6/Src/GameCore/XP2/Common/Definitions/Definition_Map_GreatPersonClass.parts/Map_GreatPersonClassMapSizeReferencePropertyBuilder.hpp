#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Map; }
namespace GameCore::Definition { class Map_GreatPersonClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Map_GreatPersonClassMapSizeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassMapSizeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ce0
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference);
};

} // namespace GameCore::Definition
