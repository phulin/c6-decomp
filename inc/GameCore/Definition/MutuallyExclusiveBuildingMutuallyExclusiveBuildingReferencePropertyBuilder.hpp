#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e50
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
};

} // namespace GameCore::Definition
