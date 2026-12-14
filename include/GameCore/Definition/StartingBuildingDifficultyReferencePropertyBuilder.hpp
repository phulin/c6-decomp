#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBuildingDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<StartingBuildingDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace GameCore::Definition
