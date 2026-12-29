#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class TechnologyRandomCost; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TechnologyRandomCostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322800
    static void AssignProperty(GameCore::Definition::TechnologyRandomCost * technologyRandomCost, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
