#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace GameCore::Unit { struct Experience; }
namespace GameCore::Player { struct ComponentID; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace Simulation::UnitSight {

using Id = std::int32_t;
using Index = std::uint32_t;
using Unit = GameCore::Unit::Instance;

}

namespace GameCore::Unit::Sight {

struct PlotEntry {
    Simulation::UnitSight::Index plot;
    Simulation::UnitSight::Id distance;

    PlotEntry(Simulation::UnitSight::Index index, Simulation::UnitSight::Id ring);
    bool operator==(const PlotEntry&) const = default;

public:
    // XP2 declaration 0x2c38670
    static void Construct();
    // XP2 declaration 0x2c45990
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Sight

namespace Simulation::UnitSight {

struct State {
    Id see_hidden = -1;
    bool through_features = false, through_terrain = false;
    std::vector<GameCore::Unit::Sight::PlotEntry> plots{};
};

}

namespace GameCore::Unit {

// The range lives in StartingUnit::sight, alongside the other unit stats.
struct SightModifiers {
    static void Reset(Simulation::UnitSight::Unit&);
    static Simulation::UnitSight::Id GetSightRange(const Simulation::UnitSight::Unit&);
    static void SetSightRange(Simulation::UnitSight::Unit&, Simulation::UnitSight::Id);
    static Simulation::UnitSight::Id GetSeeHiddenType(const Simulation::UnitSight::Unit&);
    static void SetSeeHiddenType(Simulation::UnitSight::Unit&, Simulation::UnitSight::Id);

public:
    // XP2 declaration 0x2c2cb60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace GameCore::Unit::Sight {

struct Manager {
    Simulation::Initialization::StartingGrants& units;
    const GameCore::Map::Improvement::Yields& tiles;
    GameCore::Map::Player::Visibility::Manager& visibility;

    Simulation::UnitSight::Id reveal_wonder_xp = 0;
    std::function<Simulation::UnitSight::Id(const Simulation::UnitSight::Unit&)> experience_modifier_q8{};
    std::function<GameCore::Unit::Experience&(Simulation::UnitSight::Unit&)> experience{};
    std::function<void(const GameCore::Map::IInstance::Plot&, Simulation::UnitSight::Id, GameCore::Player::ComponentID, Simulation::UnitSight::Id, bool)> visibility_changed{};
    std::function<void(const Simulation::UnitSight::Unit&, const GameCore::Map::IInstance::Plot&)> unit_saw_plot{};

    static Simulation::UnitSight::Index GetSightPlotBufferSize(Simulation::UnitSight::Id range);
    [[nodiscard]] Simulation::UnitSight::Id GetSightDistanceModifier(Simulation::UnitSight::Id owner, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y) const;
    [[nodiscard]] Simulation::UnitSight::Id GetSightThroughDistanceModifer(Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool feature, bool terrain) const;
    void GetSightPlots(Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool through_features, bool through_terrain,
                       std::vector<PlotEntry>& out) const;
    [[nodiscard]] bool IsInSightPlots(Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool through_features,
                                      Simulation::UnitSight::Id target) const;
    static bool MatchesPlot(Simulation::UnitSight::Index target, const PlotEntry& entry);
    [[nodiscard]] bool CanSeePlot(const Simulation::UnitSight::Unit*, Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::PlotCoord from, Simulation::PlotCoord to) const;
    void PolulateSight(Simulation::UnitSight::Unit&, Simulation::PlotCoord);
    void DoUpdateMap(Simulation::UnitSight::Unit&, Simulation::PlotCoord, std::span<const PlotEntry>, bool add);
    void UpdateMap(Simulation::UnitSight::Unit&, Simulation::PlotCoord, bool add);

    void ChangeSightRange(Simulation::UnitSight::Unit&, Simulation::UnitSight::Id delta);
    void SetSeeHiddenType(Simulation::UnitSight::Unit&, Simulation::UnitSight::Id);
    void SetCanSeeThroughFeatures(Simulation::UnitSight::Unit&, bool);
    void SetCanSeeThroughTerrain(Simulation::UnitSight::Unit&, bool);

public:
    // XP2 declaration 0x2c47a60
    static bool CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing);
};

} // namespace GameCore::Unit::Sight
