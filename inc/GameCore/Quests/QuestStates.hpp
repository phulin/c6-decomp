#pragma once

#include "Libraries.hpp"

namespace GameCore::Quests {

enum class QuestStates : int { INACTIVE = 0, ACTIVE = 1, COMPLETED = 2, CANCELLED = 3, };

} // namespace GameCore::Quests
