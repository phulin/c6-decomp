#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedTechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321150
    static const char * GetPropertySql();
    // XP2 declaration 0x2321160
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
