#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"

// Linux XP2 RVA 0x2721f50
GameCore::Cache::Game::Instance& GameCore::Cache::Context::EditGame() {
    return EditInstance().EditGame();
}

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721d40
const GameCore::Cache::Map::Instance & GetMap() { return GetInstance().GetMap(); }

} // namespace GameCore::Cache::Context
