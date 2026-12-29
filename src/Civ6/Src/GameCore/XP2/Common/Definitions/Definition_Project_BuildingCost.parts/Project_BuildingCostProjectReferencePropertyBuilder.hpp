#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Project_BuildingCost; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_BuildingCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_BuildingCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b8c0
    static void AssignProperty(GameCore::Definition::Project_BuildingCost * project_BuildingCost, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
