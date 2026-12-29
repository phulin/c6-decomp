#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingAdjacentResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284630
    static const char * GetPropertySql();
    // XP2 declaration 0x2284640
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference);
};

} // namespace GameCore::Definition
