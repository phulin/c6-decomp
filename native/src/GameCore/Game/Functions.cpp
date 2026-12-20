#include "GameCore/Game/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2660650
GameCore::Game::Instance & GetInstance() {
    auto* game = Context::Globals::GetGame();
    if (!game) throw std::logic_error("no active game");
    return *game;
}

} // namespace GameCore::Game
