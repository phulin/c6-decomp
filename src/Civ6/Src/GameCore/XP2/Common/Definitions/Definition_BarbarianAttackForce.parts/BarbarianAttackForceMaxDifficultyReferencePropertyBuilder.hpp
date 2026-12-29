#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BarbarianAttackForce; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BarbarianAttackForceMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianAttackForceMaxDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22832e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283320
    static void AssignProperty(GameCore::Definition::BarbarianAttackForce * barbarianAttackForce, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace GameCore::Definition
