#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BarbarianAttackForce; }
namespace GameCore::Definition { class Difficulty; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianAttackForceMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283340
    static const char * GetPropertySql();
    // XP2 declaration 0x2283350
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace GameCore::Definition
