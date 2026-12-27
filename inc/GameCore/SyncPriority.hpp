#pragma once

#include "Libraries.hpp"

#include "byte.hpp"

namespace GameCore {

enum class SyncPriority : byte { PRIORITY_NORMAL = 0, PRIORITY_FORMATIONS = 0, PRIORITY_UNITS = 1, PRIORITY_DISTRICTS = 1, PRIORITY_CITIES = 2, PRIORITY_BEHAVIORTREE_MANAGER = 3, PRIORITY_MILITARY_AI = 4, PRIORITY_BEHAVIORTREE = 5, PRIORITY_AI_CITYBUILD = 6, PRIORITY_MODIFIERS = 7, };

} // namespace GameCore
