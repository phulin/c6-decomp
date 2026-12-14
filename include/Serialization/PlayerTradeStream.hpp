#pragma once

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"

#include <span>

namespace c6::initialization {

// Definitions are in collection order. The player supplies the participant
// flag during load, even when its upkeep managers have not been installed.
struct PlayerTradeStream {
    using Definitions = std::span<const Hash>;
    using Table = std::map<Id, Id> trade::PlayerRates::*;
    using History = std::array<bool, 64>;

    const Player& player;
    trade::Player& state;
    Definitions yields, improvements, terrains;

    Id ImprovementIndex(Hash key) const;
    Id TerrainIndex(Hash key) const;
    std::ostream& WriteList(std::ostream&, const trade::Amounts&) const;
    std::istream& ReadList(std::istream&, trade::Amounts&) const;
    std::istream& ReadVersionedList(std::istream&, trade::Amounts&, Id version,
                                    Id first, trade::Amounts fallback) const;
    bool WriteImprovements(std::ostream&, Table) const;
    bool WriteTerrains(std::ostream&, Table) const;
    bool ReadImprovements(std::istream&, Table) const;
    bool ReadTerrains(std::istream&, Table) const;
    bool ReadVersionedImprovements(std::istream&, Table, Id version, Id first,
                                   const trade::Amounts& fallback) const;
    bool ReadVersionedTerrains(std::istream&, Table, Id version, Id first,
                               const trade::Amounts& fallback) const;
    static std::istream& ReadHistory(std::istream&, History&, Id version,
                                     Id first, const History& fallback);

    std::ostream& WriteTrade(std::ostream&) const;
    std::istream& ReadTrade(std::istream&) const;
};

} // namespace c6::initialization
