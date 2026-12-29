#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project_ResourceCost; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9d0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
