#pragma once

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Serialization/YieldArrayStream.hpp"

namespace Simulation::Initialization {

struct PlayerStatsStream {
    using Id = Stats::Int;
    using Hash = Stats::Hash;
    using Step = Stats::DiplomaticStep;

    GameCore::Player::Stats& state;
    CityOperations::Types<ProductionKind::unit> units;
    CityOperations::Types<ProductionKind::project> projects;
    MessageStream::YieldArrayStream yield_array;

    // Each callback handles one complete Localization::String in step order.
    std::function<void(std::ostream&, const Step&)> write_label{};
    std::function<void(std::istream&, const Step&)> read_label{};

    // A borrowed TrackedValue. The root total lives in Congress while each
    // child owns both its Q8 arithmetic and its list of nested contributions.
    struct Tracked {
        Id& total_q8;
        std::optional<Id>& minimum_q8;
        std::optional<Id>& maximum_q8;
        bool& include_steps;
        std::vector<Step>& steps;
    };
    [[nodiscard]] Tracked VictoryPoints() const;
    void SaveTracked(std::ostream&, Tracked, unsigned depth = 0) const;
    void LoadTracked(std::istream&, Tracked, unsigned depth = 0) const;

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
