#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace c6 {
struct UnitExperience;
struct NotificationTarget;
namespace initialization { struct StartingUnit; struct StartingGrants; }
namespace plot_yield { struct Rules; }
namespace visibility { struct Manager; }
}

namespace c6::unit_sight {

using Id = std::int32_t;
using Index = std::uint32_t;
using Unit = initialization::StartingUnit;

struct PlotEntry {
    Index plot;
    Id distance;

    PlotEntry(Index index, Id ring);
    bool operator==(const PlotEntry&) const = default;

#if 0 // XP2 scaffold
// GameCore::Unit::Sight::PlotEntry
public:
    // XP2 declaration 0x2c38670
    PlotEntry();
    // XP2 declaration 0x2c45990
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct State {
    Id see_hidden = -1;
    bool through_features = false, through_terrain = false;
    std::vector<PlotEntry> plots{};
};

// The range lives in StartingUnit::sight, alongside the other unit stats.
struct SightModifiers {
    static void Reset(Unit&);
    static Id GetSightRange(const Unit&);
    static void SetSightRange(Unit&, Id);
    static Id GetSeeHiddenType(const Unit&);
    static void SetSeeHiddenType(Unit&, Id);

#if 0 // XP2 scaffold
// GameCore::Unit::SightModifiers
public:
    // XP2 declaration 0x2c2cb60
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Manager {
    initialization::StartingGrants& units;
    const plot_yield::Rules& tiles;
    visibility::Manager& visibility;

    Id reveal_wonder_xp = 0;
    std::function<Id(const Unit&)> experience_modifier_q8{};
    std::function<UnitExperience&(Unit&)> experience{};
    std::function<void(const Map::Plot&, Id, NotificationTarget, Id, bool)> visibility_changed{};
    std::function<void(const Unit&, const Map::Plot&)> unit_saw_plot{};

    static Index GetSightPlotBufferSize(Id range);
    [[nodiscard]] Id GetSightDistanceModifier(Id owner, Id x, Id y) const;
    [[nodiscard]] Id GetSightThroughDistanceModifer(Id x, Id y, bool feature, bool terrain) const;
    void GetSightPlots(Id owner, Id range, Id x, Id y, bool through_features, bool through_terrain,
                       std::vector<PlotEntry>& out) const;
    [[nodiscard]] bool IsInSightPlots(Id owner, Id range, Id x, Id y, bool through_features,
                                      Id target) const;
    static bool MatchesPlot(Index target, const PlotEntry& entry);
    [[nodiscard]] bool CanSeePlot(const Unit*, Id owner, Id range, PlotCoord from, PlotCoord to) const;
    void PolulateSight(Unit&, PlotCoord);
    void DoUpdateMap(Unit&, PlotCoord, std::span<const PlotEntry>, bool add);
    void UpdateMap(Unit&, PlotCoord, bool add);

    void ChangeSightRange(Unit&, Id delta);
    void SetSeeHiddenType(Unit&, Id);
    void SetCanSeeThroughFeatures(Unit&, bool);
    void SetCanSeeThroughTerrain(Unit&, bool);

#if 0 // XP2 scaffold
// GameCore::Unit::Sight::Manager
private:
    // XP2 declaration 0x2c47a60
    static bool CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing);
#endif // XP2 scaffold
};

} // namespace c6::unit_sight
