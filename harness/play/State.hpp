// Writes the state of the game to a trace, for the original game and the
// compiled GameCore alike.
#pragma once

#include <string>
#include <vector>

#include "Play.hpp"

namespace Play {

class State {
public:
    explicit State(WriteLine write) : m_write(write) {}

    // One line per living player, city and unit, and one for each map tile that
    // changed since the last call. Fractions are in 256ths.
    void Write();

private:
    void WriteTiles();

    WriteLine m_write;
    std::vector<std::string> m_tiles;
};

} // namespace Play
