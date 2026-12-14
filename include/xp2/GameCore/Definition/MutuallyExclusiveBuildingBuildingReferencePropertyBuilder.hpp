#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e20
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
