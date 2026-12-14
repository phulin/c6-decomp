#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22832e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283320
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace xp2::GameCore::Definition
