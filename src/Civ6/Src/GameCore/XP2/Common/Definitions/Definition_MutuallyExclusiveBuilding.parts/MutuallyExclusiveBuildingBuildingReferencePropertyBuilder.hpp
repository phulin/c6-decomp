#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299e20
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
