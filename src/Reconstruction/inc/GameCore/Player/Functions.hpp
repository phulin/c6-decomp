#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

// XP2 declaration 0x2aaf200
int GetNumberOfTurnsIncurionIsRemembered(GameCore::PromiseTypes ePromiseType);
// XP2 declaration 0x2aaf9b0
int GetPromiseCompletionTurns(GameCore::PromiseTypes ePromiseType);
// XP2 declaration 0x2aaf9a0
int GetPromiseComplianceAllowanceTurns(GameCore::PromiseTypes ePromiseType);

} // namespace GameCore::Player
