#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBuilding; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingBuildingEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321240
    static const char * GetPropertySql();
    // XP2 declaration 0x2321250
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
