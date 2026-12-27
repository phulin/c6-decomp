#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/OffTurnProcessingStatus.hpp"

namespace GameCore::AI {

using ShouldContinueFunction = std::function<GameCore::AI::OffTurnProcessingStatus ()>;

} // namespace GameCore::AI
