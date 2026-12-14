#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c30
    static const char * GetPropertySql();
    // XP2 declaration 0x2299c60
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
