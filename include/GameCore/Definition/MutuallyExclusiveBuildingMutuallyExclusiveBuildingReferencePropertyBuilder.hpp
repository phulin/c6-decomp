#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
};

} // namespace GameCore::Definition
