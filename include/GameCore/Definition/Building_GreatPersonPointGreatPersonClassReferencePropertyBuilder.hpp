#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287620
    static const char * GetPropertySql();
    // XP2 declaration 0x2287680
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
