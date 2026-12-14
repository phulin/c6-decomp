#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Route_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23209a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23209c0
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
