#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e20
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
