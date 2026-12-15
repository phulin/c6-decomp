#pragma once

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Messages/CityOperation.hpp"

namespace Simulation {

// Type hashes in current collection order. All bindings are borrowed.
struct ProductionStream {
    const GameCore::Map::IInstance& map;
    CityOperations::Types<ProductionKind::building> buildings{};
    CityOperations::Types<ProductionKind::unit> units{};
    CityOperations::Types<ProductionKind::district> districts{};
    CityOperations::Types<ProductionKind::project> projects{};
    std::span<const std::uint32_t> features{};

    std::ostream& Write(std::ostream&, const GameCore::City::BuildQueue::FeatureOverride&) const;
    std::istream& Read(std::istream&, GameCore::City::BuildQueue::FeatureOverride&) const;
    std::ostream& Write(std::ostream&, const DistrictBuildingModifier&) const;
    std::istream& Read(std::istream&, DistrictBuildingModifier&) const;
    std::ostream& Write(std::ostream&, const GameCore::City::BuildQueue&) const;
    std::istream& Read(std::istream&, GameCore::City::BuildQueue&) const;
};

namespace BuildQueue {

void PushFront(GameCore::City::BuildQueue&, const GameCore::City::Operations::Operation&);
void DoTurnDeactivate(GameCore::City::BuildQueue&);
GameCore::City::BuildQueue& MoveAssign(GameCore::City::BuildQueue& destination, GameCore::City::BuildQueue&& source);

[[nodiscard]] std::uint32_t GetCurrentProductionTypeHash(const GameCore::City::BuildQueue&, const ProductionStream&);
[[nodiscard]] bool HasBeenPlaced(const GameCore::City::BuildQueue&, std::uint32_t key, const ProductionStream&);
[[nodiscard]] std::int32_t GetConstructionPlot(const GameCore::City::BuildQueue&, std::uint32_t key, const ProductionStream&);

} // namespace BuildQueue
} // namespace Simulation
