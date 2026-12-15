#pragma once

#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <optional>

namespace Simulation::Movement {

struct Parameters {
    std::int32_t city_cost;
    std::int32_t river_cost;
    std::int32_t portal_cost;
    std::int32_t embark_cost;
};

struct Grid {
    std::int32_t width;
    std::int32_t height;
    bool wrap_x;
    bool wrap_y;

    [[nodiscard]] bool IsAdjacentPlotCoord(PlotCoord first, PlotCoord second) const;
};

struct Route {
    bool pillaged;
    bool bridged;
    std::optional<float> cost;
};

struct PlacementDistrict {
    std::int32_t owner = -1;
    std::int32_t base_defense_q8 = 0;
    bool defensible = false;
    bool city_center = false;
    bool max_damage = false;
    bool complete = false;
    bool pillaged = false;
};

struct PathFeature {
    struct Movement {
        bool passthrough;
        bool destination;
    };
    std::optional<Movement> first_movement;
    std::int32_t danger;
};

// A missing definition contributes no change. A missing district has no free-embark flag.
struct Plot {
    PlotCoord location{};
    bool city = false;
    bool water = false;
    bool has_city_attributes = false;
    bool city_domain_valid = false;
    bool district_complete = false;
    std::optional<bool> district_free_embark;
    std::optional<std::int32_t> terrain_cost;
    std::optional<std::int32_t> feature_change;
    std::optional<std::int32_t> improvement_change;
    std::optional<Route> route;

    std::int32_t terrain = -1, owner = -1, city_owner = -1, district_type = -1;
    bool impassable = false, mountain = false;
    std::optional<bool> terrain_shallow{};
    std::int8_t cliffs = 0;
    std::int16_t city_domains = 0;
    std::optional<PlacementDistrict> district{};
    std::int8_t river_crossings = 0;
    std::int32_t improvement = -1, improvement_owner = -1;
    bool improvement_pillaged = false;
    std::int32_t feature = -1, influence = 0;
    bool hills = false, canyon = false;
    std::optional<PathFeature> path_feature{};

    [[nodiscard]] bool IsShallowWater() const;
    [[nodiscard]] bool IsCliffCrossing(std::int32_t direction) const;
    [[nodiscard]] static std::int32_t GetDomainMask(std::int32_t domain);
    [[nodiscard]] bool IsDomainMaskValid(std::int32_t mask) const;
    [[nodiscard]] bool IsDomainValid(std::int32_t domain) const;
    [[nodiscard]] std::int32_t GetMovementCost(std::int32_t city_cost) const;
};

struct Ignores {
    bool terrain;
    bool feature;
    bool rivers;
    bool shores;

    bool operator==(const Ignores&) const = default;
};

} // namespace Simulation::Movement
