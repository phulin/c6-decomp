#pragma once

#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Player/Trade.hpp"

#include <span>

namespace Simulation::Initialization {

// Definitions are in collection order. The player supplies the participant
// flag during load, even when its upkeep managers have not been installed.
struct PlayerTradeStream {
    using Definitions = std::span<const Hash>;
    using Table = Simulation::Trade::PlayerRates::Table Simulation::Trade::PlayerRates::*;
    using History = eastl::vector<bool>;

    const GameCore::Player::Instance& player;
    GameCore::Player::Trade& state;
    Definitions yields, improvements, terrains;

    Id ImprovementIndex(Hash key) const;
    Id TerrainIndex(Hash key) const;
    std::ostream& WriteList(std::ostream&, const Trade::Amounts&) const;
    std::istream& ReadList(std::istream&, Trade::Amounts&) const;
    std::istream& ReadVersionedList(std::istream&, Trade::Amounts&, Id version,
                                    Id first, Trade::Amounts fallback) const;
    bool WriteImprovements(std::ostream&, Table) const;
    bool WriteTerrains(std::ostream&, Table) const;
    bool ReadImprovements(std::istream&, Table) const;
    bool ReadTerrains(std::istream&, Table) const;
    bool ReadVersionedImprovements(std::istream&, Table, Id version, Id first,
                                   const Trade::Amounts& fallback) const;
    bool ReadVersionedTerrains(std::istream&, Table, Id version, Id first,
                               const Trade::Amounts& fallback) const;
    static std::istream& ReadHistory(std::istream&, History&, Id version,
                                     Id first, const History& fallback);

    std::ostream& WriteTrade(std::ostream&) const;
    std::istream& ReadTrade(std::istream&) const;
};

} // namespace Simulation::Initialization
