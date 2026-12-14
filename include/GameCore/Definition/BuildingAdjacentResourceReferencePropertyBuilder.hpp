#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingAdjacentResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284630
    static const char * GetPropertySql();
    // XP2 declaration 0x2284640
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference);
};

} // namespace GameCore::Definition
