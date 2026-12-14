#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BarbarianAttackForceMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283340
    static const char * GetPropertySql();
    // XP2 declaration 0x2283350
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace xp2::GameCore::Definition
