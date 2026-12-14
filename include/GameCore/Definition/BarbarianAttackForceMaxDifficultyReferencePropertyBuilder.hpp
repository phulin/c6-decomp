#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<BarbarianAttackForceMaxDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace GameCore::Definition
