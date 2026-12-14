#pragma once

#include "GameCore/ObjectPairing/Manager.hpp"

#include <optional>

namespace Simulation::Initialization {
struct GrantPlayer;
}

namespace GameCore::Map { struct UnitContainer; }

namespace Simulation::Initialization {
struct Occupant;
}

namespace Simulation {

// One entry in the owner's unit list. Aircraft being inspected or moved need a manager.
struct RebaseMember {
    TurnUnit& unit;
    GameCore::Unit::Operations::Manager* manager = nullptr;
    std::optional<std::int32_t> definition_air_slots{};
    std::int32_t extra_air_slots = 0;

    [[nodiscard]] GameCore::Player::ComponentID GetComponentID() const noexcept;
    void ChangeAirSlotModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetAirSlots() const noexcept;
};

struct Rebase {
    using Locations = std::vector<std::uint32_t>;
    ImprovementCapture& owner;
    GameCore::Map::UnitContainer& occupants;
    std::map<std::int32_t, std::uint8_t>& layer_zero_counts;
    std::vector<RebaseMember> units{};
    // Resolve the new end-turn plot when using SetAirUnit.
    std::function<UnitEndPlot*(std::int32_t)> end_plot{};

    // Bind when the operation managers use this player's starting units.
    Initialization::GrantPlayer* roster = nullptr;

    // Install borrowed callbacks. Keep this object alive and the unit list stable.
    void BindCapture();
    void BindChildren(SkipTurn::MoveServices& world);
    void BindAirPlacement(SkipTurn::MoveServices& world);

    [[nodiscard]] std::span<const Initialization::Occupant> GetUnits(PlotCoord) const;
    void InspectImprovement(const RebaseMember&, const GameCore::Map::IInstance::Plot& origin, std::int32_t range,
                            const GameCore::Map::IInstance::Plot& candidate, Locations& out) const;
    [[nodiscard]] bool GetReBaseLocations(const RebaseMember*, const GameCore::Map::IInstance::Plot*, Locations&) const;
    bool TryReBase(RebaseMember*, const GameCore::Map::IInstance::Plot*, bool notify);
    bool ReBaseUnit(RebaseMember&, PlotCoord origin, PlotCoord destination, bool notify);
    bool MoveUnit(RebaseMember&, PlotCoord destination);
    bool PlaceUnit(RebaseMember&, PlotCoord destination);
    std::int32_t SetAirUnit(RebaseMember&, PlotCoord destination, std::uint32_t options,
                            std::uint32_t validate);

    RebaseMember* Find(GameCore::Player::ComponentID);

private:
    RebaseMember& Member(const GameCore::Unit::Operations::Manager&);
    bool Pair(RebaseMember&, const GameCore::Map::IInstance::Plot&);
};

} // namespace Simulation
