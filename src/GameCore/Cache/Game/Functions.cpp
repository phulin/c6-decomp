#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "au/GameCore/Cache/Game/Functions.cpp.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b70
GameCore::Cache::Game::Instance & EditInstance() { return GameCore::Cache::Context::EditGame(); }

} // namespace GameCore::Cache::Game
