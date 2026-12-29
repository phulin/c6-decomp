#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource_Consumption; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Resource_ConsumptionTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320500
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
