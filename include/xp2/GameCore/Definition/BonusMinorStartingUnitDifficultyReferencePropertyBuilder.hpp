#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BonusMinorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BonusMinorStartingUnitDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284110
    static const char * GetPropertySql();
    // XP2 declaration 0x2284150
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace xp2::GameCore::Definition
