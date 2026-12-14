#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MajorStartingUnitDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<MajorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace GameCore::Definition
