#pragma once

#include "GameCore/Game/ReligionData.hpp"

#include <cstddef>
#include <span>
#include <vector>

namespace Simulation::Religion {

// Existing read-only scenarios can borrow their initial rows. A game that
// starts editing takes its own copy so that additions preserve manager order.
class ReligionStore {
public:
    ReligionStore() = default;
    ReligionStore(std::span<const GameCore::Game::ReligionData> rows);
    ReligionStore(const GameCore::Game::ReligionData* rows, std::size_t count);
    template<std::size_t N>
    ReligionStore(const GameCore::Game::ReligionData (&rows)[N]) : initial(rows) {}
    [[nodiscard]] std::span<const GameCore::Game::ReligionData> Rows() const;
    std::vector<GameCore::Game::ReligionData>& Edit();

private:
    std::span<const GameCore::Game::ReligionData> initial{};
    std::vector<GameCore::Game::ReligionData> owned{};
};

} // namespace Simulation::Religion
