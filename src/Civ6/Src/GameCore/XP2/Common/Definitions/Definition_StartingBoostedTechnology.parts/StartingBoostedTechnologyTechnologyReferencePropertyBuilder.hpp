#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class StartingBoostedTechnology; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingBoostedTechnologyTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321180
    static const char * GetPropertySql();
    // XP2 declaration 0x2321190
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
