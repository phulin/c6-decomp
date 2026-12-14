#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostHandlerBoostTypeReferencePropertyBuilder : public ScalerPropertyBuilder<BoostHandlerBoostTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284560
    static const char * GetPropertySql();
    // XP2 declaration 0x2284590
    static void AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference);
};

} // namespace GameCore::Definition
