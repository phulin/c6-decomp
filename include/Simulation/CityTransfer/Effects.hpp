#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Simulation/CityTransfer/Types.hpp"
#include "Simulation/Initialization/Types.hpp"

#include <functional>
#include <optional>
#include <span>
#include <string>

namespace GameCore::City { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation { struct FreeCityTransfer; struct DistrictWork; }

namespace Simulation::CityTransfer {

enum class Step {
    losing, transferring, remove_governor, destroying, plot_yields, valid_domains,
    building, expel, spies, city_ai, monopolies, properties, rebelled, kept, command,
    occupied, last_occupied, liberated, razed, displace_spies, remove_parks
};

struct Effects {
    // Synchronous subscribers. The integer is the player, plot or definition
    // index for this step. No callback may invalidate the city.
    std::function<void(Step, GameCore::City::Instance&, Int)> signal{};
    std::function<void(Hash type, const GameCore::City::Instance&, Int previous)> report{};
    std::function<void(Int player, Hash type, const GameCore::City::Instance&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const GameCore::City::Instance&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(GameCore::Player::ComponentID)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
    std::function<bool(Int player, Int territory, Int reason, std::optional<PlotCoord>)> expel_territory{};
    std::function<void(Int player, Int reason, PlotCoord, bool)> expel_tile{};
    std::function<Hash(const GameCore::Unit::Instance&, std::span<const GameCore::Player::ComponentID>)>
        friendly_count{};
    std::function<void(Hash event, WorkerCityID, PlotCoord)> removed{};
    std::function<void(GameCore::Player::ComponentID, PlotCoord)> displace{};
    std::function<void(const std::string&)> release_name{};
    std::function<void(Int player, Hash type, PlotCoord)> capital_notice{};
    std::function<void(Hash event, PlotCoord, Int palace)> palace_placed{};
    std::function<void(Hash event, WorkerCityID source, WorkerCityID destination, Int work, Int palace)>
        moved_work{};
    std::function<DistrictWork*(GameCore::City::Instance&, PlotCoord, Int type, bool complete, bool notify)> create_district{};
    std::function<void(GameCore::City::Instance&, DistrictWork&)> place_district{};
    std::function<void(GameCore::City::Instance&, Int plot)> enable_canal{};
    std::function<void(GameCore::City::Instance&, Int plot)> destroy_district{};
    std::function<void(GameCore::City::Instance&, Hash type, bool begin)> report_block{};
    // Save while the source exists, apply to the new record after conquest.
    std::function<std::function<void(GameCore::City::Instance&)>(const GameCore::City::Instance&)> save_properties{};
};

} // namespace Simulation::CityTransfer
