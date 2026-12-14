#pragma once

#include "GameCore/Game/Instance.hpp"

#include <memory>

namespace c6 {

struct PlayerUpkeep;
namespace found_city { struct Record; }
namespace initialization { struct StartingGrants; }

// Local driver for the two-capital scenario. References into the game, player
// managers and city rosters remain stable for the lifetime of this session.
class GameSession {
public:
    GameSession();
    ~GameSession();
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

    Game game;
    [[nodiscard]] const Processor& turns() const;
    [[nodiscard]] const initialization::StartingGrants& units() const;
    [[nodiscard]] const PlayerUpkeep& player(std::int32_t id) const;
    [[nodiscard]] const found_city::Record& capital(std::int32_t id) const;
    [[nodiscard]] bool ready(std::int32_t id) const;
    [[nodiscard]] bool processing() const;
    [[nodiscard]] std::int32_t pending() const;

private:
    struct Hotseat;
    std::unique_ptr<Hotseat> live;
    const Hotseat& state() const;
    friend void game_command(std::istream&, std::ostream&, GameSession&);
};

void game_command(std::istream&, std::ostream&, GameSession&);

} // namespace c6
