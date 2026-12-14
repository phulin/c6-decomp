#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatWorkEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWorkEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296470
    static const char * GetPropertySql();
    // XP2 declaration 0x2296480
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
