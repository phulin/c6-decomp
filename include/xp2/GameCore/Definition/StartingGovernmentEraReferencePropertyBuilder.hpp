#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingGovernmentEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23212d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212e0
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
