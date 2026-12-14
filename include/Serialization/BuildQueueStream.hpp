#pragma once

#include "GameCore/Messages/CityOperation.hpp"

namespace c6 {

// Type hashes in current collection order. All bindings are borrowed.
struct ProductionStream {
    const Map& map;
    city_operations::Types<ProductionKind::building> buildings{};
    city_operations::Types<ProductionKind::unit> units{};
    city_operations::Types<ProductionKind::district> districts{};
    city_operations::Types<ProductionKind::project> projects{};
    std::span<const std::uint32_t> features{};

    std::ostream& Write(std::ostream&, const CityBuildQueue::FeatureOverride&) const;
    std::istream& Read(std::istream&, CityBuildQueue::FeatureOverride&) const;
    std::ostream& Write(std::ostream&, const DistrictBuildingModifier&) const;
    std::istream& Read(std::istream&, DistrictBuildingModifier&) const;
    std::ostream& Write(std::ostream&, const CityBuildQueue&) const;
    std::istream& Read(std::istream&, CityBuildQueue&) const;
};

namespace build_queue {

void PushFront(CityBuildQueue&, const BuildOperation&);
void DoTurnDeactivate(CityBuildQueue&);
CityBuildQueue& MoveAssign(CityBuildQueue& destination, CityBuildQueue&& source);

[[nodiscard]] std::uint32_t GetCurrentProductionTypeHash(const CityBuildQueue&, const ProductionStream&);
[[nodiscard]] bool HasBeenPlaced(const CityBuildQueue&, std::uint32_t key, const ProductionStream&);
[[nodiscard]] std::int32_t GetConstructionPlot(const CityBuildQueue&, std::uint32_t key, const ProductionStream&);

} // namespace build_queue
} // namespace c6
