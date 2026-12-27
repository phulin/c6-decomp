#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class MajorStartingUnit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MajorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22997d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299800
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace GameCore::Definition
