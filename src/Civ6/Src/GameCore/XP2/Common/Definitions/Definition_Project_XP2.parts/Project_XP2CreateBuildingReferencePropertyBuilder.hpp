#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_XP2CreateBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bd90
    static const char * GetPropertySql();
    // XP2 declaration 0x229bda0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference);
};

} // namespace GameCore::Definition
