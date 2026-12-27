#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/FixedPoint.hpp"

namespace GameCore::AI {

// XP2 declaration 0x1fc84a0
void InitializeIndices();
// XP2 declaration 0x1fc9480
bool IsActive();
// XP2 declaration 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);

} // namespace GameCore::AI
