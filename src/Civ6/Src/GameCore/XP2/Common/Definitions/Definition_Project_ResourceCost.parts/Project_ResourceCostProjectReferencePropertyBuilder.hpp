#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Project_ResourceCost; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_ResourceCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b960
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9a0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
