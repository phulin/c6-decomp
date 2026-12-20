#pragma once

#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Simulation/CityYieldEffects.hpp"
#include "Simulation/YieldIndexList.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Simulation::PlotYield { struct DistrictState; }

namespace Simulation {

struct DistrictAppeal {
    std::int32_t yield, minimum, amount;
};

// Whole units. Changes and modifiers are indexed by the initialized yield collection.
struct DistrictYields {
    using Index = std::int32_t;
    const GameCore::Map::Improvement::Yields& rules;
    const PlotYield::DistrictState& state;
    const GameCore::Map::IInstance::Plot& plot;
    // Only detached district calculations keep local lists. Placed districts use their archive.
    YieldIndexList changes{std::vector<Index>(CityYieldCount(rules))};
    YieldIndexList base_changes{std::vector<Index>(changes.values.size())};
    YieldIndexList adjacency_percent{std::vector<Index>(changes.values.size())};
    std::vector<DistrictAppeal> appeal{};
    std::vector<GameCore::District::AdjacencyBonusMirror> mirrors{};

    void AddAppealYieldChange(Index yield, Index minimum, Index amount);
    void RemoveAppealYieldChange(Index yield, Index minimum, Index amount);
    [[nodiscard]] std::size_t YieldCount() const;
    void ChangeYieldChange(Index yield, Index amount);
    void ChangeBaseYieldChange(Index yield, Index amount);
    void ChangeAdjacencyYieldModifier(Index yield, Index percent);
    void AddYieldAdjacencyBonusMirror(Index from, Index to);
    void RemoveYieldAdjacencyBonusMirror(Index from, Index to);
    [[nodiscard]] Index GetYieldChange(Index yield) const;
    [[nodiscard]] Index GetBaseYieldChange(Index yield) const;
    [[nodiscard]] Index GetAdjacencyYieldModifier(Index yield) const;

    [[nodiscard]] Index GetAppealYield(Index yield) const;
    [[nodiscard]] Index GetAdjacencyYield(Index yield, bool modified) const;
    [[nodiscard]] Index GetBaseYield(Index yield) const;
    [[nodiscard]] Index GetYield(Index yield) const;
};

} // namespace Simulation
