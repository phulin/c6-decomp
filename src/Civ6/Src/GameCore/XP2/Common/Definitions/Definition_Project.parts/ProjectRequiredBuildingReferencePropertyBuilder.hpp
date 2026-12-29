#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ProjectRequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b400
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace GameCore::Definition
