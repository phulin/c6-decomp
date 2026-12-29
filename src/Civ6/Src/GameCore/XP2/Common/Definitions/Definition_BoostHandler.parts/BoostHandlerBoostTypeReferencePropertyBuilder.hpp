#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BoostHandler; }
namespace GameCore::Definition { class BoostName; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostHandlerBoostTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284560
    static const char * GetPropertySql();
    // XP2 declaration 0x2284590
    static void AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference);
};

} // namespace GameCore::Definition
