#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22832e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283320
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace GameCore::Definition
