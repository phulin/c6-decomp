#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartingBuildingDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23211e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211f0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace xp2::GameCore::Definition
