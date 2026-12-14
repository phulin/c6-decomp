#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e50
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
};

} // namespace xp2::GameCore::Definition
