#pragma once

#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"

#include <array>
#include <stdexcept>

namespace {
using namespace Simulation::Influence;
constexpr Id city = 3, sender = 0, rival = 1;
constexpr Player owner{sender, true, CivilizationLevel{true, false}};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Game {
    GameCore::Game::DiplomaticRelations relations{7};
    std::array<GameCore::Player::Diplomacy, 7> diplomacy{};
    std::array<GameCore::Player::Influence, 7> influence{};
    std::array<Simulation::DismissalCommands::Player, 7> levy{};
    EnvoyOrders orders{relations};

    Game() {
        for (Id i = 0; i < 7; ++i) {
            diplomacy[i].player = i;
            relations.players[i] = &diplomacy[i];
            auto kind = i == city ? Kind::minor : Kind::major;
            levy[i].level = CivilizationLevel{i != city, i == city};
            orders.players.emplace(i, EnvoyPlayer{influence[i], levy[i], kind});
        }
        orders.alive = {sender, rival, city};
        orders.turn = 17;
    }
};

} // namespace
