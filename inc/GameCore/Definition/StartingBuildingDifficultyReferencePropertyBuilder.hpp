#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class StartingBuilding; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211f0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace GameCore::Definition
