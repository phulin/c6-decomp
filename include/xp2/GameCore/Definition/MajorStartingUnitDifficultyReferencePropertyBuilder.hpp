#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MajorStartingUnitDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22997d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299800
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference);
};

} // namespace xp2::GameCore::Definition
