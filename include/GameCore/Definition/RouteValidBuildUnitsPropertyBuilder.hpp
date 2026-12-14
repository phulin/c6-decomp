#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RouteValidBuildUnitsPropertyBuilder : public CollectionPropertyBuilder<RouteValidBuildUnitsPropertyBuilder, Route_ValidBuildUnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
