#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Improvement; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingAdjacentImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284600
    static const char * GetPropertySql();
    // XP2 declaration 0x2284610
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference);
};

} // namespace GameCore::Definition
