#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"

// Linux XP2 RVA 0x2721f50
GameCore::Cache::Game::Instance& GameCore::Cache::Context::EditGame() {
    return EditInstance().EditGame();
}
