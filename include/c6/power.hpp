#pragma once

#include "c6/city_turn.hpp"
#include "c6/stockpile.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace c6 {

struct ResourceClimate;
struct RegionalDistrict;
namespace governors { struct Governors; }

struct PowerCity {
    WorkerCityID key;
    std::int32_t center;  // Map index.
    CityPower& power;
    PowerContext context;

    [[nodiscard]] static bool IsValidID(WorkerCityID key);
};

// Joined Building_XP2 and Building rows in Building_XP2 order. Use -1 for a missing reference.
struct PowerPlant {
    std::int32_t building, resource, regional_range;
};

struct PowerFuel {
    std::int32_t resource, power;
};

struct ConvertResourceResults {
    std::int32_t consumed, generated_q8, surplus_q8;

    ConvertResourceResults();
    bool operator==(const ConvertResourceResults&) const = default;

#if 0 // XP2 scaffold
// GameCore::Player::Resources::ConvertResourceResults
public:
    // XP2 declaration 0x2b74c30
    GameCore::Player::Resources::ConvertResourceResults & operator=(GameCore::Player::Resources::ConvertResourceResults &&);
#endif // XP2 scaffold
};

// Owned cities in iterator order, with live power, building and production components.
// The climate manager supplies the joined Resource_Consumption power and CO2 values.
struct PowerNetwork {
    std::int32_t owner;
    ResourceClimate& climate;
    std::span<const PowerCity> cities{};
    std::span<const PowerPlant> plants{};
    const Map* map = nullptr;
    // Resolve a district by building plot. A missing district disqualifies the plant.
    std::function<const RegionalDistrict*(std::int32_t plot)> district{};
    const governors::Governors* governors = nullptr;
    bool major = true;
    std::optional<std::int32_t> turn{};
    std::function<void(WorkerCityID target, std::int32_t resource)> signal{};
    // Event 0x37fae0c3, first fuel in sorted order after the resource change block.
    std::function<void(std::int32_t resource)> report_resource{};
    std::function<bool(PlotCoord)> visible{};
    // Event 0x45b517d6 and notification 0xeb589825 before localization.
    std::function<void(WorkerCityID generator, PlotCoord, std::int32_t resource,
                       std::int32_t consumed, std::int32_t delivered)> report{};
    std::function<void(WorkerCityID target, std::int32_t required, std::int32_t supplied)> notify{};
};

}  // namespace c6
