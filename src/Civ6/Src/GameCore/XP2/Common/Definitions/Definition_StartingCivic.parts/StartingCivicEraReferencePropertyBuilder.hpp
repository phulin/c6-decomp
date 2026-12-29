#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingCivic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartingCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212b0
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
