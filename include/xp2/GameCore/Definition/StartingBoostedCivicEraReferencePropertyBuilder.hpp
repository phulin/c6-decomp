#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321120
    static const char * GetPropertySql();
    // XP2 declaration 0x2321130
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
