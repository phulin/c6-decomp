#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public ScalerPropertyBuilder<Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
