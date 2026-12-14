#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RoutePrereqEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RoutePrereqEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23205e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320600
    static void AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference);
};

} // namespace xp2::GameCore::Definition
