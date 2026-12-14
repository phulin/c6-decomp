#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RoutePrereqEraReferencePropertyBuilder : public ScalerPropertyBuilder<RoutePrereqEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference);
};

} // namespace GameCore::Definition
