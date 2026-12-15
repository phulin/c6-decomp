#pragma once

#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/Context.hpp"

#include <memory>

namespace Simulation {

struct PlayerUpkeep;
}

namespace GameCore::Barbarian { struct Manager; }
namespace GameCore::City { struct Instance; }

namespace Simulation {
namespace Initialization { struct StartingGrants; }

// Local driver for the two-capital scenario. References into the game, player
// managers and city rosters remain stable for the lifetime of this session.
class GameSession {
    Components::Context component_context;
    Components::Game owner{component_context, {}};
public:
    GameSession();
    ~GameSession();
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

    GameCore::Game::Instance& game = owner;
    [[nodiscard]] const GameCore::Phase::Processor& turns() const;
    [[nodiscard]] const Initialization::StartingGrants& units() const;
    [[nodiscard]] const PlayerUpkeep& player(std::int32_t id) const;
    [[nodiscard]] const GameCore::City::Instance& capital(std::int32_t id) const;
    [[nodiscard]] const GameCore::Barbarian::Manager& barbarians() const;
    [[nodiscard]] bool ready(std::int32_t id) const;
    [[nodiscard]] bool processing() const;
    [[nodiscard]] bool has_pending_messages() const;

private:
    struct Hotseat;
    std::unique_ptr<Hotseat> live;
    const Hotseat& state() const;
    friend void game_command(std::istream&, std::ostream&, GameSession&);
};

void game_command(std::istream&, std::ostream&, GameSession&);

} // namespace Simulation
