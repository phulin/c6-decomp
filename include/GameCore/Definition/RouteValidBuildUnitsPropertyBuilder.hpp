#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class RouteValidBuildUnitsPropertyBuilder : public CollectionPropertyBuilder<RouteValidBuildUnitsPropertyBuilder, Route_ValidBuildUnitReferenceCollection> {
public:
    // XP2 declaration 0x2320620
    static const char * GetPropertySql();
    // XP2 declaration 0x23206b0
    static void AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
