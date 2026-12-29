#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285840
    static const char * GetPropertySql();
    // XP2 declaration 0x2285850
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
