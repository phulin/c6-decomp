#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BonusMinorStartingUnit; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BonusMinorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284110
    static const char * GetPropertySql();
    // XP2 declaration 0x2284150
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace GameCore::Definition
