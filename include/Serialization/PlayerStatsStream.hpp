#pragma once

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Serialization/YieldArrayStream.hpp"

namespace Simulation::Initialization {

struct PlayerStatsStream {
    using Id = Stats::Int;
    using Hash = Stats::Hash;

    GameCore::Player::Stats& state;
    CityOperations::Types<ProductionKind::unit> units;
    CityOperations::Types<ProductionKind::project> projects;
    MessageStream::YieldArrayStream yield_array;

    bool WriteUnits(std::ostream&) const;
    bool ReadUnits(std::istream&) const;
    bool WriteProjects(std::ostream&) const;
    bool ReadProjects(std::istream&) const;
    bool ReadVersionedProjects(std::istream&, Id version, Id since, Id fallback) const;
    bool ReadVersionedYields(std::istream&, Id version, Id since, Id fallback_q8) const;

    std::ostream& WriteStats(std::ostream&) const;
    std::istream& ReadStats(std::istream&) const;
};

} // namespace Simulation::Initialization
