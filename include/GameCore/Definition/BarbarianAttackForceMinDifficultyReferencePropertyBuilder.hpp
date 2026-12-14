#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianAttackForceMinDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<BarbarianAttackForceMinDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace GameCore::Definition
