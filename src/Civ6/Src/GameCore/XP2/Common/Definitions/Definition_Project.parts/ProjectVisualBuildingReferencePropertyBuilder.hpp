#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ProjectVisualBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b420
    static const char * GetPropertySql();
    // XP2 declaration 0x229b430
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};

} // namespace GameCore::Definition
