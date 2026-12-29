#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class StartingBuilding; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingBuildingDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321210
    static const char * GetPropertySql();
    // XP2 declaration 0x2321220
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
