#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWorkEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296470
    static const char * GetPropertySql();
    // XP2 declaration 0x2296480
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
