#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class InitializationState : int { UNINITIALIZED = 0, INITIALIZING = 1, INITIALIZED = 2, UNINITIALIZING = 3, };

} // namespace GameCore::AI
