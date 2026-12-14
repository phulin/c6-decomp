#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/RandomEvents.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace GameCore::Map::Improvement { struct Builder; }

namespace Simulation::Weather {

using Simulation::RandomEvents::Damage;

using Simulation::RandomEvents::Hash;
using World::Id;
using World::PossibleEvent;

}

namespace GameCore::Game::Climate {

struct Storm {
    // Linux XP2 RVA 0x2734f20
    Storm() = default;
    // Linux XP2 RVA 0x273b300
    Storm(const Storm&) = default;
    // Linux XP2 RVA 0x2734e80
    Storm(Storm&&) noexcept = default;
    Storm& operator=(const Storm&) = default;
    Storm& operator=(Storm&&) noexcept = default;
    Storm(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start, Simulation::Weather::Id current, Simulation::Weather::Id wind, Simulation::Weather::Id strength,
          std::vector<Simulation::Weather::Id> path = {}, std::vector<Simulation::Weather::Id> hits = {}, std::string label = {}, bool live = true)
        : type(kind), start_turn(turn), start_plot(start), current_plot(current), direction(wind),
          severity(strength), endpoints(std::move(path)), affected(std::move(hits)),
          name(std::move(label)), active(live) {}

    Simulation::Weather::Id type = -1, start_turn = 0, start_plot = -1, current_plot = -1, direction = -1, severity = -1;
    std::vector<Simulation::Weather::Id> endpoints{}, affected{};
    std::string name{};
    bool active = true;
    [[nodiscard]] Simulation::Weather::Id GetTurnEndPlot() const;

public:
    // XP2 declaration 0x2730510
    GameCore::Game::Climate::Storm & Assign(const GameCore::Game::Climate::Storm & rhs);
    // XP2 declaration 0x2730580
    GameCore::Game::Climate::Storm & Assign(GameCore::Game::Climate::Storm && rhs);
    // XP2 declaration 0x2734ab0
    void Destruct();
    // XP2 declaration 0x29750b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Drought {
    // Linux XP2 RVA 0x27338f0
    Drought() = default;
    // Linux XP2 RVA 0x273b950
    Drought(const Drought&) = default;
    // Linux XP2 RVA 0x2733880
    Drought(Drought&&) noexcept = default;
    Drought& operator=(const Drought&) = default;
    Drought& operator=(Drought&&) noexcept = default;
    Drought(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start, Simulation::Weather::Id end, Simulation::Weather::Id current, Simulation::Weather::Id strength,
            std::vector<Simulation::Weather::Id> tiles = {}, std::string label = {}, bool live = true,
            std::optional<std::size_t> index = {})
        : type(kind), start_turn(turn), start_plot(start), end_turn(end), current_plot(current),
          severity(strength), plots(std::move(tiles)), name(std::move(label)), active(live),
          yield_index(index) {}

    Simulation::Weather::Id type = -1, start_turn = 0, start_plot = -1, end_turn = 0, current_plot = -1, severity = -1;
    std::vector<Simulation::Weather::Id> plots{};
    std::string name{};
    bool active = true;
    // Projection into the shared plot-yield manager, assigned at registration.
    std::optional<std::size_t> yield_index{};
    // Linux XP2 RVA 0x2974030
    [[nodiscard]] bool IsActive() const { return active; }
    // Linux XP2 RVA 0x2974c30
    [[nodiscard]] Simulation::Weather::Id GetCurrentPlot() const { return current_plot; }
    // Linux XP2 RVA 0x2974c50
    [[nodiscard]] Simulation::Weather::Id GetEndTurn() const { return end_turn; }
    [[nodiscard]] Simulation::Weather::Id GetTurnEndPlot() const;

public:
    // XP2 declaration 0x2730720
    GameCore::Game::Climate::Drought & Assign(const GameCore::Game::Climate::Drought & rhs);
    // XP2 declaration 0x2730790
    GameCore::Game::Climate::Drought & Assign(GameCore::Game::Climate::Drought && rhs);
    // XP2 declaration 0x27334a0
    void Destruct();
    // XP2 declaration 0x2975140
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct OneOff {
    // Linux XP2 RVA 0x27322c0
    OneOff() = default;
    // Linux XP2 RVA 0x273bf50
    OneOff(const OneOff&) = default;
    // Linux XP2 RVA 0x2732250
    OneOff(OneOff&&) noexcept = default;
    OneOff& operator=(const OneOff&) = default;
    OneOff& operator=(OneOff&&) noexcept = default;
    OneOff(Simulation::Weather::Id kind, Simulation::Weather::Id turn, Simulation::Weather::Id start, Simulation::Weather::Id strength, std::vector<Simulation::Weather::Id> tiles = {}, std::string label = {})
        : type(kind), start_turn(turn), start_plot(start), severity(strength),
          plots(std::move(tiles)), name(std::move(label)) {}

    Simulation::Weather::Id type = -1, start_turn = 0, start_plot = -1, severity = -1;
    std::vector<Simulation::Weather::Id> plots{};
    std::string name{};
    // Linux XP2 RVA 0x2974dc0
    [[nodiscard]] Simulation::Weather::Id GetType() const { return type; }
    // Linux XP2 RVA 0x29740e0
    [[nodiscard]] const std::vector<Simulation::Weather::Id>& GetPlots() const { return plots; }

public:
    // XP2 declaration 0x2730a40
    GameCore::Game::Climate::OneOff & Assign(const GameCore::Game::Climate::OneOff & rhs);
    // XP2 declaration 0x2731e90
    void Destruct();
    // XP2 declaration 0x2732430
    GameCore::Game::Climate::OneOff & Assign(GameCore::Game::Climate::OneOff && rhs);
    // XP2 declaration 0x2974680
    const char * GetName() const;
    // XP2 declaration 0x29751d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {

struct Wind {
    Id direction, minimum_latitude, maximum_latitude, weight;
};

struct NoticeRule {
    Id event;
    Hash notification;
    std::optional<Id> min_turn{}, max_turn{}, compilation_radius{};
};

struct Pending {
    Id plot, rule;
    Damage damage{};
    Id fertility = 0;
};

struct Notice {
    Hash notification;
    Id event, plot;
    Damage damage{};
    Id fertility = 0;
    std::string name{};
    Id direction = -1, remaining = 0;
};

struct Effects {
    // Bind the player name manager's citizen selector with source 0.
    std::function<std::string(Id player, GameCore::Random&)> citizen_name{};
    std::function<bool(Id player, Id plot)> revealed{};
    std::function<void(Id player, const Notice&)> notify{};
    std::function<void(Id plot, Id improvement)> improvement_changed{};
    // Raw event hashes, component index, event type and location.
    std::function<void(Hash, Id id, Id type, Id plot, std::span<const Id> path)> report{};
};

}

namespace GameCore::Game::Climate {

struct ClimateData {
    Simulation::RandomEvents::Manager& events;
    std::vector<Storm>& storms = events.climate.storms;
    std::vector<Drought>& droughts = events.climate.droughts;
    std::vector<OneOff>& one_offs = events.climate.one_offs;
    std::vector<GameCore::StormID>& active_storms = events.climate.active_storms;
    std::vector<Simulation::Weather::Id>& active_droughts = events.climate.active_droughts;
    std::vector<Simulation::Weather::Id>& active_one_offs = events.climate.active_one_offs;
    std::vector<Simulation::Weather::NoticeRule> notices{};
    std::vector<Simulation::Weather::Pending>& pending = events.climate.pending;
    std::vector<Simulation::Weather::Wind> winds{};
    Simulation::Weather::Id top_latitude = 90, bottom_latitude = -90;
    bool vertical_wrap_only = false, generating = false;
    std::set<Simulation::Weather::Id> coastal_land{}, nonreplaceable_features{};
    std::vector<Simulation::Weather::Id> alive_majors{};
    std::map<Simulation::Weather::Id, Simulation::Weather::Id> starts{};
    std::map<Simulation::Weather::Id, std::string> city_names{}, continent_names{}; // By plot.
    Simulation::Weather::Effects effects{};

    [[nodiscard]] const Storm* GetStormByID(GameCore::StormID id) const;
    [[nodiscard]] const Drought* GetDroughtByID(Simulation::Weather::Id id) const;
    [[nodiscard]] const OneOff* GetOneOffByID(Simulation::Weather::Id id) const;
    [[nodiscard]] const Storm* GetStormByIndex(Simulation::Weather::Id index) const;
    [[nodiscard]] const Drought* GetDroughtByIndex(Simulation::Weather::Id index) const;
    [[nodiscard]] const OneOff* GetOneOffByIndex(Simulation::Weather::Id index) const;
    [[nodiscard]] const Storm* GetActiveStormByIndex(Simulation::Weather::Id index) const;
    [[nodiscard]] const Drought* GetActiveDroughtByIndex(Simulation::Weather::Id index) const;
    [[nodiscard]] Simulation::Weather::Id GetNumStorms() const;
    [[nodiscard]] Simulation::Weather::Id GetNumStorms(Simulation::Weather::Id type, Simulation::Weather::Id severity) const;
    [[nodiscard]] Simulation::Weather::Id GetNumDroughts() const;
    [[nodiscard]] Simulation::Weather::Id GetNumDroughts(Simulation::Weather::Id type, Simulation::Weather::Id severity) const;
    [[nodiscard]] Simulation::Weather::Id GetNumActiveStorms() const;
    [[nodiscard]] Simulation::Weather::Id GetNumActiveStorms(Simulation::Weather::Id type, Simulation::Weather::Id severity) const;
    [[nodiscard]] Simulation::Weather::Id GetNumActiveDroughts() const;
    [[nodiscard]] Simulation::Weather::Id GetNumActiveDroughts(Simulation::Weather::Id type, Simulation::Weather::Id severity) const;
    [[nodiscard]] GameCore::StormID GetFirstActiveStorm() const;
    [[nodiscard]] GameCore::StormID GetNextActiveStorm(GameCore::StormID id) const;
    [[nodiscard]] Simulation::Weather::Id GetFirstActiveDrought() const;
    [[nodiscard]] Simulation::Weather::Id GetNextActiveDrought(Simulation::Weather::Id id) const;
    [[nodiscard]] bool IsDroughtActive(Simulation::Weather::Id id) const;
    [[nodiscard]] bool HaveActiveStorm() const;
    [[nodiscard]] bool HaveActiveDrought() const;
    [[nodiscard]] std::vector<Simulation::Weather::Id> GetStormPlots(const Storm&) const;
    Simulation::Weather::Id GetStormPlots(GameCore::StormID id, std::vector<Simulation::Weather::Id>& out) const;
    Simulation::Weather::Id GetDroughtPlots(const Drought&, std::vector<Simulation::Weather::Id>& out) const;
    Simulation::Weather::Id GetDroughtPlots(Simulation::Weather::Id id, std::vector<Simulation::Weather::Id>& out) const;
    Simulation::Weather::Id GetOneOffPlots(const OneOff&, std::vector<Simulation::Weather::Id>& out) const;
    Simulation::Weather::Id GetOneOffPlots(Simulation::Weather::Id id, std::vector<Simulation::Weather::Id>& out) const;
    [[nodiscard]] const Storm* GetActiveStormAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] const Drought* GetActiveDroughtAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetActiveStormIDAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetActiveDroughtIDAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetActiveStormTypeAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetActiveDroughtTypeAtPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetPreviousStormDistanceFromPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] Simulation::Weather::Id GetPreviousDroughtDistanceFromPlot(Simulation::Weather::Id plot) const;
    [[nodiscard]] bool IsStormRevealed(const Storm&, Simulation::Weather::Id player) const;
    [[nodiscard]] bool IsDroughtRevealed(const Drought&, Simulation::Weather::Id player) const;
    bool IsStormRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const;
    [[nodiscard]] bool IsDroughtRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const;
    [[nodiscard]] bool IsOneOffRevealed(Simulation::Weather::Id id, Simulation::Weather::Id player) const;
    [[nodiscard]] bool IsOneOffRevealed(const OneOff& site, Simulation::Weather::Id player) const;
    [[nodiscard]] bool HasHexSufferedStorm(Simulation::Weather::Id plot) const;
    void SetStormInactive(GameCore::StormID id);
    void SetDroughtInactive(Simulation::Weather::Id id);
    void SetOneOffInactive(Simulation::Weather::Id id);

    [[nodiscard]] bool IsTerrainValid(Simulation::Weather::Id type, Simulation::Weather::Id terrain) const;
    // Linux XP2 RVA 0x29712d0
    [[nodiscard]] bool IsTerrainValid(const Simulation::World::PossibleEvent& event, Simulation::Weather::Id terrain) const {
        return IsTerrainValid(event.type, terrain);
    }
    [[nodiscard]] bool IsFeatureValid(Simulation::Weather::Id type, Simulation::Weather::Id feature) const;
    // Linux XP2 RVA 0x29718e0
    [[nodiscard]] bool IsFeatureValid(Simulation::World::PossibleEvent& event, Simulation::Weather::Id feature) const {
        return IsFeatureValid(event.type, feature);
    }
    [[nodiscard]] bool IsValidDroughtTile(Simulation::Weather::Id type, Simulation::Weather::Id plot) const;
    [[nodiscard]] bool IsValidOneOffTile(Simulation::Weather::Id type, Simulation::Weather::Id plot) const;
    bool FindRequiredTilesAroundPlot(Simulation::Weather::Id plot, Simulation::Weather::Hash count, const std::function<bool(Simulation::Weather::Id)>& valid,
                                     std::vector<Simulation::Weather::Id>& out) const;
    [[nodiscard]] Simulation::Weather::Id ScoreStormPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count, Simulation::Weather::Id spacing) const;
    [[nodiscard]] Simulation::Weather::Id ScoreDroughtPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count, Simulation::Weather::Id spacing) const;
    [[nodiscard]] Simulation::Weather::Id ScoreOneOffPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id count) const;
    [[nodiscard]] std::vector<Simulation::Weather::Id> ComputeDroughtPlots(const Drought&) const;
    [[nodiscard]] std::vector<Simulation::Weather::Id> ComputeOneOffPlots(const OneOff&, Simulation::Weather::Id plot) const;
    Simulation::Weather::Id ChooseStormStartPlot(Simulation::Weather::Id type, GameCore::Random&) const;
    Simulation::Weather::Id ChooseDroughtStartPlot(Simulation::Weather::Id type, GameCore::Random&) const;
    Simulation::Weather::Id ChooseOneOffStartPlot(Simulation::Weather::Id type, GameCore::Random&) const;

    [[nodiscard]] Simulation::Weather::Id GetPlotLatitude(Simulation::Weather::Id plot) const;
    Simulation::Weather::Id GetStormDirection(Simulation::Weather::Id plot, GameCore::Random&) const;
    Simulation::Weather::Id GetNextStormPlot(Simulation::Weather::Id type, Simulation::Weather::Id plot, Simulation::Weather::Id& movement, GameCore::Random&) const;
    [[nodiscard]] Simulation::Weather::Id GetStormNearestPlayer(Simulation::Weather::Id plot) const;
    std::string GetStormName(Simulation::Weather::Id plot, GameCore::Random&) const;
    [[nodiscard]] std::string GetDroughtName(Simulation::Weather::Id plot) const;
    [[nodiscard]] std::string GetOneOffName(Simulation::Weather::Id plot) const;

    void ApplyStormEffects(Storm&, Simulation::Weather::Id scale, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage&, Simulation::Weather::Id& fertility, GameCore::Random&);
    void ApplyDroughtEffects(const Drought&, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage&, Simulation::Weather::Id& fertility, GameCore::Random&);
    void ApplyOneOffEffects(const OneOff&, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage&, Simulation::Weather::Id& fertility, GameCore::Random&);
    void SendNotification(const Storm&, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage, Simulation::Weather::Id fertility) const;
    void SendNotification(const Drought&, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage, Simulation::Weather::Id fertility) const;
    void SendNotification(const OneOff&, Simulation::Weather::Id turn, Simulation::RandomEvents::Damage, Simulation::Weather::Id fertility);
    void SendNotifications(Simulation::Weather::Id turn);
    void TriggerEvent(const Simulation::World::PossibleEvent&, GameCore::Game::HistoricalEvent&, GameCore::Random&);
    void CheckForEndingDroughts(Simulation::Weather::Id turn);
    void MoveActiveStorms(Simulation::Weather::Id turn, GameCore::Random&);
    void DoActiveOneOffs(Simulation::Weather::Id turn, GameCore::Random&);
    void ContinueEvents(Simulation::Weather::Id turn, GameCore::Random&);

};

} // namespace GameCore::Game::Climate

namespace Simulation::Weather {

// Tile predicates and visitors retained by the footprint search.
struct StormCandidate {
    const GameCore::Game::Climate::ClimateData& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct DroughtCandidate {
    const GameCore::Game::Climate::ClimateData& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct DroughtFootprint {
    const GameCore::Game::Climate::ClimateData& weather;
    const GameCore::Game::Climate::Drought& site;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct OneOffCandidate {
    const GameCore::Game::Climate::ClimateData& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct OneOffFootprint {
    const GameCore::Game::Climate::ClimateData& weather;
    const GameCore::Game::Climate::OneOff& site;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct InnerDisk {
    std::vector<bool>& eligible;
    std::vector<Id>& plots;
    const std::function<bool(Id)>& valid;
    void operator()(const GameCore::Map::IInstance::Plot* tile) const;
};

struct OuterRing {
    std::vector<bool>& eligible;
    std::vector<Id>& plots;
    const std::function<bool(Id)>& valid;
    void operator()(const GameCore::Map::IInstance::Plot* tile) const;
};

} // namespace Simulation::Weather

namespace Simulation::Climate {

struct OneOffModel {
    const GameCore::Game::Climate::ClimateData& values;
    const GameCore::Game::Climate::OneOff* GetOneOffByID(Int id) const;
    Int GetOneOffPlots(const GameCore::Game::Climate::OneOff& site, std::vector<Int>& out) const;
};

}

namespace GameCore::Game::Climate {

struct StormModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x2974330
    [[nodiscard]] const Storm* GetStormByID(GameCore::StormID id) const {
        return values.GetStormByID(id);
    }
    // Linux XP2 RVA 0x2974f10
    [[nodiscard]] bool HaveActiveStorm() const { return values.HaveActiveStorm(); }
    // Linux XP2 RVA 0x213d1e0
    [[nodiscard]] const Storm* GetActiveStormAtPlot(Simulation::Climate::Int plot) const {
        return values.GetActiveStormAtPlot(plot);
    }
    // Linux XP2 RVA 0x2a135e0
    [[nodiscard]] GameCore::StormID GetFirstActiveStorm() const { return values.GetFirstActiveStorm(); }
    // Linux XP2 RVA 0x2a13600
    Simulation::Climate::Int GetStormPlots(GameCore::StormID id, std::vector<Simulation::Climate::Int>& out) const {
        return values.GetStormPlots(id, out);
    }
    // Linux XP2 RVA 0x29749f0
    [[nodiscard]] std::vector<Simulation::Climate::Int> GetStormPlots(const Storm& site) const {
        return values.GetStormPlots(site);
    }
    // Linux XP2 RVA 0x2974950
    [[nodiscard]] Simulation::Climate::Int GetPreviousStormDistanceFromPlot(Simulation::Climate::Int plot) const {
        return values.GetPreviousStormDistanceFromPlot(plot);
    }
    // Linux XP2 RVA 0x2974b60
    [[nodiscard]] bool IsStormRevealed(const Storm& site, Simulation::Climate::Int player) const {
        return values.IsStormRevealed(site, player);
    }
    // Linux XP2 RVA 0x2974c40
    [[nodiscard]] bool HasHexSufferedStorm(Simulation::Climate::Int plot) const {
        return values.HasHexSufferedStorm(plot);
    }

public:
    // XP2 declaration 0x2730d00
    static void Construct();
    // XP2 declaration 0x2730db0
    void Destruct();
    // XP2 declaration 0x2c87c70
    int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    Simulation::Climate::Int GetNumStorms() const;
    // XP2 declaration 0x2c87ca0
    int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    Simulation::Climate::Int GetNumActiveStorms() const;
    Simulation::Climate::Int GetActiveStormTypeAtPlot(Simulation::Climate::Int plot) const;
    Simulation::Climate::Int GetActiveStormIDAtPlot(Simulation::Climate::Int plot) const;
    // XP2 declaration 0x2c87cf0
    GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    bool IsStormRevealed(Simulation::Climate::Int id, Simulation::Climate::Int player) const;
    const Storm* GetActiveStormByIndex(Simulation::Climate::Int index) const;
    const Storm* GetStormByIndex(Simulation::Climate::Int index) const;
};

struct DroughtModel {
    const ClimateData& values;
    // Linux XP2 RVA 0x2974360
    [[nodiscard]] const Drought* GetDroughtByID(Simulation::Climate::Int id) const {
        return values.GetDroughtByID(id);
    }
    // Linux XP2 RVA 0x2974f00
    [[nodiscard]] bool HaveActiveDrought() const { return values.HaveActiveDrought(); }
    // Linux XP2 RVA 0x21d5d40
    [[nodiscard]] Simulation::Climate::Int GetActiveDroughtTypeAtPlot(Simulation::Climate::Int plot) const {
        return values.GetActiveDroughtTypeAtPlot(plot);
    }
    // Linux XP2 RVA 0x2974c20
    [[nodiscard]] Simulation::Climate::Int GetPreviousDroughtDistanceFromPlot(Simulation::Climate::Int plot) const {
        return values.GetPreviousDroughtDistanceFromPlot(plot);
    }
    // Linux XP2 RVA 0x2974c10
    [[nodiscard]] bool IsDroughtRevealed(const Drought& site, Simulation::Climate::Int player) const {
        return values.IsDroughtRevealed(site, player);
    }
    [[nodiscard]] bool IsDroughtRelatedImprovement(Simulation::Climate::Int type, Simulation::Climate::Int improvement,
                                                   const GameCore::Map::Improvement::Builder& rules) const;

public:
    // XP2 declaration 0x2730d10
    static void Construct();
    // XP2 declaration 0x2730da0
    void Destruct();
    [[nodiscard]] Simulation::Climate::Int GetNumDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const;
    [[nodiscard]] Simulation::Climate::Int GetNumDroughts() const;
    [[nodiscard]] Simulation::Climate::Int GetNumActiveDroughts(Simulation::Climate::Int type, Simulation::Climate::Int severity) const;
    Simulation::Climate::Int GetNumActiveDroughts() const;
    // XP2 declaration 0x2c87dd0
    unsigned int GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    const Drought* GetActiveDroughtByIndex(Simulation::Climate::Int index) const;
    Simulation::Climate::Int GetDroughtPlots(const Drought& site, std::vector<Simulation::Climate::Int>& out) const;
    const Drought* GetActiveDroughtAtPlot(Simulation::Climate::Int plot) const;
    Simulation::Climate::Int GetActiveDroughtIDAtPlot(Simulation::Climate::Int plot) const;
};

} // namespace GameCore::Game::Climate
