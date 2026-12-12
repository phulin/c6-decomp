#pragma once

#include "c6/growth.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <iosfwd>
#include <map>

namespace c6 {

struct Game {
    Random gameplay;
    Random map;
    Random policy;
    std::map<std::uint32_t, CityGrowth> cities;
    bool initialized = false;

    Game() = default;
    Game(const Game& other);
    Game& operator=(const Game&) = default;
    Game& operator=(Game&&) noexcept = default;
};

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, Game& game);

}  // namespace c6
