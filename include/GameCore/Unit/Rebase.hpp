#pragma once

#include "GameCore/ObjectPairing/Manager.hpp"

#include <optional>

namespace c6::initialization {
struct GrantPlayer;
struct UnitContainer;
struct Occupant;
}

namespace c6 {

// One entry in the owner's unit list. Aircraft being inspected or moved need a manager.
struct RebaseMember {
    TurnUnit& unit;
    skip_turn::Manager* manager = nullptr;
    std::optional<std::int32_t> definition_air_slots{};
    std::int32_t extra_air_slots = 0;

    [[nodiscard]] NotificationTarget GetComponentID() const noexcept;
    void ChangeAirSlotModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetAirSlots() const noexcept;
};

struct Rebase {
    using Locations = std::vector<std::uint32_t>;
    ImprovementCapture& owner;
    initialization::UnitContainer& occupants;
    std::map<std::int32_t, std::uint8_t>& layer_zero_counts;
    std::vector<RebaseMember> units{};
    // Resolve the new end-turn plot when using SetAirUnit.
    std::function<UnitEndPlot*(std::int32_t)> end_plot{};

    // Bind when the operation managers use this player's starting units.
    initialization::GrantPlayer* roster = nullptr;

    // Install borrowed callbacks. Keep this object alive and the unit list stable.
    void BindCapture();
    void BindChildren(skip_turn::MoveServices& world);
    void BindAirPlacement(skip_turn::MoveServices& world);

    [[nodiscard]] std::span<const initialization::Occupant> GetUnits(PlotCoord) const;
    void InspectImprovement(const RebaseMember&, const Map::Plot& origin, std::int32_t range,
                            const Map::Plot& candidate, Locations& out) const;
    [[nodiscard]] bool GetReBaseLocations(const RebaseMember*, const Map::Plot*, Locations&) const;
    bool TryReBase(RebaseMember*, const Map::Plot*, bool notify);
    bool ReBaseUnit(RebaseMember&, PlotCoord origin, PlotCoord destination, bool notify);
    bool MoveUnit(RebaseMember&, PlotCoord destination);
    bool PlaceUnit(RebaseMember&, PlotCoord destination);
    std::int32_t SetAirUnit(RebaseMember&, PlotCoord destination, std::uint32_t options,
                            std::uint32_t validate);

    RebaseMember* Find(NotificationTarget);

private:
    RebaseMember& Member(const skip_turn::Manager&);
    bool Pair(RebaseMember&, const Map::Plot&);
};

} // namespace c6
