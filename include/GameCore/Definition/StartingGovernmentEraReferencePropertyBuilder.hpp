#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingGovernmentEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23212d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212e0
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
