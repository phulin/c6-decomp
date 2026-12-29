#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBoostedTechnology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingBoostedTechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321150
    static const char * GetPropertySql();
    // XP2 declaration 0x2321160
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
