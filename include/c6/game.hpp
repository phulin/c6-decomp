#pragma once

#include "c6/growth.hpp"
#include "c6/random.hpp"
#include "c6/rules/rules_catalog.hpp"

#include <cstdint>
#include <iosfwd>
#include <map>

namespace c6 {

class Processor;

// One tracked variable. A null membership flag represents an unattached variable.
struct SyncRandomVariable {
    Random& value;
    bool* changed;
    Random& edit() noexcept;
};

struct Game {
    GameCore::Game::GlobalParameters parameters;
    [[nodiscard]] const GameCore::Game::GlobalParameters& GetParameters();

    Random gameplay;
    Random map;
    Random policy;
    std::map<std::uint32_t, City> cities;
    bool initialized = false;
    bool gameplay_changed = false;

    Random& EditSyncRandom() noexcept;
    Random& GetSyncRandom() noexcept;
    [[nodiscard]] const Random& GetSyncRandom() const noexcept;

    [[nodiscard]] bool IsTurnProcessing(const Processor&) const noexcept;
    [[nodiscard]] bool IsHumanFirstActivated(const Processor&) const noexcept;
    [[nodiscard]] std::int32_t GetCurrentTurnPhase(const Processor&) const noexcept;
    [[nodiscard]] std::uint32_t GetCurrentTurnSegment(const Processor&) const;
    [[nodiscard]] bool IsAllowStrategicCommands(const Processor&, std::int32_t player) const;
    [[nodiscard]] bool IsAllowTacticalCommands(const Processor&, std::int32_t player) const;

    Game() = default;
    Game(const Game& other);
    Game& operator=(const Game&) = default;
    Game& operator=(Game&&) noexcept = default;

};

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, Game& game);

}  // namespace c6
