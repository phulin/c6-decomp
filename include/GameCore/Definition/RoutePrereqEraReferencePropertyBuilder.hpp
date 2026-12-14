#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RoutePrereqEraReferencePropertyBuilder : public ScalerPropertyBuilder<RoutePrereqEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320600
    static void AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference);
};

} // namespace GameCore::Definition
