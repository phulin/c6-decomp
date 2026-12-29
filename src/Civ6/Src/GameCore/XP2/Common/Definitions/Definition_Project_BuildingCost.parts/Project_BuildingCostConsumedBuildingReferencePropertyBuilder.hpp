#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project_BuildingCost; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_BuildingCostConsumedBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostConsumedBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b850
    static const char * GetPropertySql();
    // XP2 declaration 0x229b890
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Building * consumedBuildingReference);
};

} // namespace GameCore::Definition
