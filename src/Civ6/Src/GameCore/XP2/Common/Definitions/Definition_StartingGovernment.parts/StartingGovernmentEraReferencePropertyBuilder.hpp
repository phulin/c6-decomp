#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingGovernment; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingGovernmentEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212e0
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
