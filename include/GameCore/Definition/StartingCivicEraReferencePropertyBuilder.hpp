#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingCivicEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23212a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212b0
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
