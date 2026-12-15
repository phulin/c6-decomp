#pragma once

#include "GameCore/City/ProductionItem.hpp"
#include <functional>
#include <optional>
#include <span>

namespace GameCore::Map { struct IInstance; }

namespace Simulation { struct DistrictWork; struct ZoningDefinition; }
namespace GameCore::Map::Plot { struct CityAttributes; }
namespace GameCore::Game::Fallout { struct Manager; }

namespace Simulation {

[[nodiscard]] bool IsHash(std::uint32_t id) noexcept;
[[nodiscard]] std::int32_t DistrictTypeIndex(std::span<const ZoningDefinition> definitions, std::int32_t type);

// Bind to one city. Domain and fallout writes update the live plot arrays when supplied.
// Keep these references valid while the queue is bound.
struct PillageEffects {
    using Index = std::int32_t;
    const GameCore::Map::IInstance& map;
    bool editable_map = true; // Buildings can signal even when EditMap is unavailable.
    std::span<GameCore::Map::Plot::CityAttributes> plots{};
    GameCore::Game::Fallout::Manager* fallout = nullptr;
    std::optional<Index> building_repair_percent{}; // Shared with districts. Otherwise use DistrictProduction.
    std::function<bool(Index building)> bridge{};
    std::function<void(ProductionItem, Index plot, Index actor)> notify{}; // Owner, 0x0cfc1e1c
    std::function<void(Index building, bool pillaged)> building_changed{};
    std::function<void(Index building, Index plot, bool pillaged)> report_building{}; // 0xe66012a7, 0x51330671
    std::function<void(Index plot)> update_appeal{}, disable_canal{};
    std::function<void(DistrictWork&)> district_pillaged{};
};

} // namespace Simulation
