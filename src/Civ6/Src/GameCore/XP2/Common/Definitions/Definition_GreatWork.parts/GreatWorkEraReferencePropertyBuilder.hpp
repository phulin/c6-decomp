#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GreatWork; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GreatWorkEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296470
    static const char * GetPropertySql();
    // XP2 declaration 0x2296480
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
