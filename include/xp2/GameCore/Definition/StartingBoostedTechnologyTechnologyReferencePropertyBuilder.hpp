#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedTechnologyTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321180
    static const char * GetPropertySql();
    // XP2 declaration 0x2321190
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference);
};

} // namespace xp2::GameCore::Definition
