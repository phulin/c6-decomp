#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Route_ResourceCost; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Route_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23209a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23209c0
    static void AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
