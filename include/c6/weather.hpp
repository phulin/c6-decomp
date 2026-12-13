#pragma once

#include "c6/random_events.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace c6::builder { struct World; }

namespace c6::weather {

using random_events::Damage;
using random_events::HistoricalEvent;
using random_events::Hash;
using world::Id;
using world::PossibleEvent;

struct Storm {
    // Linux XP2 RVA 0x2734f20
    Storm() = default;
    // Linux XP2 RVA 0x273b300
    Storm(const Storm&) = default;
    // Linux XP2 RVA 0x2734e80
    Storm(Storm&&) noexcept = default;
    Storm& operator=(const Storm&) = default;
    Storm& operator=(Storm&&) noexcept = default;
    Storm(Id kind, Id turn, Id start, Id current, Id wind, Id strength,
          std::vector<Id> path = {}, std::vector<Id> hits = {}, std::string label = {}, bool live = true)
        : type(kind), start_turn(turn), start_plot(start), current_plot(current), direction(wind),
          severity(strength), endpoints(std::move(path)), affected(std::move(hits)),
          name(std::move(label)), active(live) {}

    Id type = -1, start_turn = 0, start_plot = -1, current_plot = -1, direction = -1, severity = -1;
    std::vector<Id> endpoints{}, affected{};
    std::string name{};
    bool active = true;
    [[nodiscard]] Id GetTurnEndPlot() const;

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Storm
public:
    // XP2 declaration 0x2734ab0
    ~Storm();
    // XP2 declaration 0x29750b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2730510
    GameCore::Game::Climate::Storm & operator=(const GameCore::Game::Climate::Storm & rhs);
    // XP2 declaration 0x2730580
    GameCore::Game::Climate::Storm & operator=(GameCore::Game::Climate::Storm && rhs);
#endif // XP2 scaffold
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
    Drought(Id kind, Id turn, Id start, Id end, Id current, Id strength,
            std::vector<Id> tiles = {}, std::string label = {}, bool live = true,
            std::optional<std::size_t> index = {})
        : type(kind), start_turn(turn), start_plot(start), end_turn(end), current_plot(current),
          severity(strength), plots(std::move(tiles)), name(std::move(label)), active(live),
          yield_index(index) {}

    Id type = -1, start_turn = 0, start_plot = -1, end_turn = 0, current_plot = -1, severity = -1;
    std::vector<Id> plots{};
    std::string name{};
    bool active = true;
    // Projection into the shared plot-yield manager, assigned at registration.
    std::optional<std::size_t> yield_index{};
    // Linux XP2 RVA 0x2974030
    [[nodiscard]] bool IsActive() const { return active; }
    // Linux XP2 RVA 0x2974c30
    [[nodiscard]] Id GetCurrentPlot() const { return current_plot; }
    // Linux XP2 RVA 0x2974c50
    [[nodiscard]] Id GetEndTurn() const { return end_turn; }
    [[nodiscard]] Id GetTurnEndPlot() const;

#if 0 // XP2 scaffold
// GameCore::Game::Climate::Drought
public:
    // XP2 declaration 0x27334a0
    ~Drought();
    // XP2 declaration 0x2975140
    AutoVariableString toString() const;
    // XP2 declaration 0x2730720
    GameCore::Game::Climate::Drought & operator=(const GameCore::Game::Climate::Drought & rhs);
    // XP2 declaration 0x2730790
    GameCore::Game::Climate::Drought & operator=(GameCore::Game::Climate::Drought && rhs);
    // No separate body
    GameCore::RandomEventTypes GetType() const;
    // No separate body
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // No separate body
    const GameCore::Game::Climate::PlotIndexVector & GetPlots() const;
    // No separate body
    const char * GetName() const;
#endif // XP2 scaffold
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
    OneOff(Id kind, Id turn, Id start, Id strength, std::vector<Id> tiles = {}, std::string label = {})
        : type(kind), start_turn(turn), start_plot(start), severity(strength),
          plots(std::move(tiles)), name(std::move(label)) {}

    Id type = -1, start_turn = 0, start_plot = -1, severity = -1;
    std::vector<Id> plots{};
    std::string name{};
    // Linux XP2 RVA 0x2974dc0
    [[nodiscard]] Id GetType() const { return type; }
    // Linux XP2 RVA 0x29740e0
    [[nodiscard]] const std::vector<Id>& GetPlots() const { return plots; }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOff
public:
    // XP2 declaration 0x2731e90
    ~OneOff();
    // XP2 declaration 0x29751d0
    AutoVariableString toString() const;
    // XP2 declaration 0x2730a40
    GameCore::Game::Climate::OneOff & operator=(const GameCore::Game::Climate::OneOff & rhs);
    // XP2 declaration 0x2732430
    GameCore::Game::Climate::OneOff & operator=(GameCore::Game::Climate::OneOff && rhs);
    // No separate body
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // XP2 declaration 0x2974680
    const char * GetName() const;
#endif // XP2 scaffold
};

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
    std::function<std::string(Id player, Random&)> citizen_name{};
    std::function<bool(Id player, Id plot)> revealed{};
    std::function<void(Id player, const Notice&)> notify{};
    std::function<void(Id plot, Id improvement)> improvement_changed{};
    // Raw event hashes, component index, event type and location.
    std::function<void(Hash, Id id, Id type, Id plot, std::span<const Id> path)> report{};
};

struct Manager {
    random_events::Manager& events;
    std::vector<Storm>& storms = events.climate.storms;
    std::vector<Drought>& droughts = events.climate.droughts;
    std::vector<OneOff>& one_offs = events.climate.one_offs;
    std::vector<Id>& active_storms = events.climate.active_storms;
    std::vector<Id>& active_droughts = events.climate.active_droughts;
    std::vector<Id>& active_one_offs = events.climate.active_one_offs;
    std::vector<NoticeRule> notices{};
    std::vector<Pending>& pending = events.climate.pending;
    std::vector<Wind> winds{};
    Id top_latitude = 90, bottom_latitude = -90;
    bool vertical_wrap_only = false, generating = false;
    std::set<Id> coastal_land{}, nonreplaceable_features{};
    std::vector<Id> alive_majors{};
    std::map<Id, Id> starts{};
    std::map<Id, std::string> city_names{}, continent_names{}; // By plot.
    Effects effects{};

    [[nodiscard]] const Storm* GetStormByID(Id id) const;
    [[nodiscard]] const Drought* GetDroughtByID(Id id) const;
    [[nodiscard]] const OneOff* GetOneOffByID(Id id) const;
    [[nodiscard]] const Storm* GetStormByIndex(Id index) const;
    [[nodiscard]] const Drought* GetDroughtByIndex(Id index) const;
    [[nodiscard]] const OneOff* GetOneOffByIndex(Id index) const;
    [[nodiscard]] const Storm* GetActiveStormByIndex(Id index) const;
    [[nodiscard]] const Drought* GetActiveDroughtByIndex(Id index) const;
    [[nodiscard]] Id GetNumStorms() const;
    [[nodiscard]] Id GetNumStorms(Id type, Id severity) const;
    [[nodiscard]] Id GetNumDroughts() const;
    [[nodiscard]] Id GetNumDroughts(Id type, Id severity) const;
    [[nodiscard]] Id GetNumActiveStorms() const;
    [[nodiscard]] Id GetNumActiveStorms(Id type, Id severity) const;
    [[nodiscard]] Id GetNumActiveDroughts() const;
    [[nodiscard]] Id GetNumActiveDroughts(Id type, Id severity) const;
    [[nodiscard]] Id GetFirstActiveStorm() const;
    [[nodiscard]] Id GetNextActiveStorm(Id id) const;
    [[nodiscard]] Id GetFirstActiveDrought() const;
    [[nodiscard]] Id GetNextActiveDrought(Id id) const;
    [[nodiscard]] bool IsDroughtActive(Id id) const;
    [[nodiscard]] bool HaveActiveStorm() const;
    [[nodiscard]] bool HaveActiveDrought() const;
    [[nodiscard]] std::vector<Id> GetStormPlots(const Storm&) const;
    Id GetStormPlots(Id id, std::vector<Id>& out) const;
    Id GetDroughtPlots(const Drought&, std::vector<Id>& out) const;
    Id GetDroughtPlots(Id id, std::vector<Id>& out) const;
    Id GetOneOffPlots(const OneOff&, std::vector<Id>& out) const;
    Id GetOneOffPlots(Id id, std::vector<Id>& out) const;
    [[nodiscard]] const Storm* GetActiveStormAtPlot(Id plot) const;
    [[nodiscard]] const Drought* GetActiveDroughtAtPlot(Id plot) const;
    [[nodiscard]] Id GetActiveStormIDAtPlot(Id plot) const;
    [[nodiscard]] Id GetActiveDroughtIDAtPlot(Id plot) const;
    [[nodiscard]] Id GetActiveStormTypeAtPlot(Id plot) const;
    [[nodiscard]] Id GetActiveDroughtTypeAtPlot(Id plot) const;
    [[nodiscard]] Id GetPreviousStormDistanceFromPlot(Id plot) const;
    [[nodiscard]] Id GetPreviousDroughtDistanceFromPlot(Id plot) const;
    [[nodiscard]] bool IsStormRevealed(const Storm&, Id player) const;
    [[nodiscard]] bool IsDroughtRevealed(const Drought&, Id player) const;
    [[nodiscard]] bool HasHexSufferedStorm(Id plot) const;
    void SetStormInactive(Id id);
    void SetDroughtInactive(Id id);
    void SetOneOffInactive(Id id);

    [[nodiscard]] bool IsTerrainValid(Id type, Id terrain) const;
    // Linux XP2 RVA 0x29712d0
    [[nodiscard]] bool IsTerrainValid(const PossibleEvent& event, Id terrain) const {
        return IsTerrainValid(event.type, terrain);
    }
    [[nodiscard]] bool IsFeatureValid(Id type, Id feature) const;
    [[nodiscard]] bool IsValidDroughtTile(Id type, Id plot) const;
    [[nodiscard]] bool IsValidOneOffTile(Id type, Id plot) const;
    bool FindRequiredTilesAroundPlot(Id plot, Hash count, const std::function<bool(Id)>& valid,
                                     std::vector<Id>& out) const;
    [[nodiscard]] Id ScoreStormPlot(Id type, Id plot, Id count, Id spacing) const;
    [[nodiscard]] Id ScoreDroughtPlot(Id type, Id plot, Id count, Id spacing) const;
    [[nodiscard]] Id ScoreOneOffPlot(Id type, Id plot, Id count) const;
    [[nodiscard]] std::vector<Id> ComputeDroughtPlots(const Drought&) const;
    [[nodiscard]] std::vector<Id> ComputeOneOffPlots(const OneOff&, Id plot) const;
    Id ChooseStormStartPlot(Id type, Random&) const;
    Id ChooseDroughtStartPlot(Id type, Random&) const;
    Id ChooseOneOffStartPlot(Id type, Random&) const;

    [[nodiscard]] Id GetPlotLatitude(Id plot) const;
    Id GetStormDirection(Id plot, Random&) const;
    Id GetNextStormPlot(Id type, Id plot, Id& movement, Random&) const;
    [[nodiscard]] Id GetStormNearestPlayer(Id plot) const;
    std::string GetStormName(Id plot, Random&) const;
    [[nodiscard]] std::string GetDroughtName(Id plot) const;
    [[nodiscard]] std::string GetOneOffName(Id plot) const;

    void ApplyStormEffects(Storm&, Id scale, Id turn, Damage&, Id& fertility, Random&);
    void ApplyDroughtEffects(const Drought&, Id turn, Damage&, Id& fertility, Random&);
    void ApplyOneOffEffects(const OneOff&, Id turn, Damage&, Id& fertility, Random&);
    void SendNotification(const Storm&, Id turn, Damage, Id fertility) const;
    void SendNotification(const Drought&, Id turn, Damage, Id fertility) const;
    void SendNotification(const OneOff&, Id turn, Damage, Id fertility);
    void SendNotifications(Id turn);
    void TriggerEvent(const PossibleEvent&, HistoricalEvent&, Random&);
    void CheckForEndingDroughts(Id turn);
    void MoveActiveStorms(Id turn, Random&);
    void DoActiveOneOffs(Id turn, Random&);
    void ContinueEvents(Id turn, Random&);

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ClimateData
public:
    // XP2 declaration 0x2968d10
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2c87e50
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2c87e60
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87e70
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87e80
    int GetNextSeaLevelRiseTurns() const;
    // No separate body
    const GameCore::Game::Climate::ResourceConsumedList & GetResourceConsumedList() const;
    // No separate body
    const GameCore::Game::Climate::CarbonSequesteredList & GetCarbonSequesteredList() const;
    // XP2 declaration 0x2969be0
    bool IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a5f0
    bool IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a8a0
    bool IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a8f0
    bool IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2967d70
    Manager(FAutoArchive & kParentArchive);
#endif // XP2 scaffold
};

// Tile predicates and visitors retained by the footprint search.
struct StormCandidate {
    const Manager& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct DroughtCandidate {
    const Manager& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct DroughtFootprint {
    const Manager& weather;
    const Drought& site;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct OneOffCandidate {
    const Manager& weather;
    Id type;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct OneOffFootprint {
    const Manager& weather;
    const OneOff& site;
    [[nodiscard]] bool operator()(Id plot) const;
};

struct InnerDisk {
    std::vector<bool>& eligible;
    std::vector<Id>& plots;
    const std::function<bool(Id)>& valid;
    void operator()(const Map::Plot* tile) const;
};

struct OuterRing {
    std::vector<bool>& eligible;
    std::vector<Id>& plots;
    const std::function<bool(Id)>& valid;
    void operator()(const Map::Plot* tile) const;
};

} // namespace c6::weather

namespace c6::climate {

struct StormModel {
    const weather::Manager& values;
    // Linux XP2 RVA 0x2974330
    [[nodiscard]] const weather::Storm* GetStormByID(Int id) const {
        return values.GetStormByID(id);
    }
    // Linux XP2 RVA 0x2974f10
    [[nodiscard]] bool HaveActiveStorm() const { return values.HaveActiveStorm(); }
    // Linux XP2 RVA 0x213d1e0
    [[nodiscard]] const weather::Storm* GetActiveStormAtPlot(Int plot) const {
        return values.GetActiveStormAtPlot(plot);
    }
    // Linux XP2 RVA 0x2a135e0
    [[nodiscard]] Int GetFirstActiveStorm() const { return values.GetFirstActiveStorm(); }
    // Linux XP2 RVA 0x2a13600
    Int GetStormPlots(Int id, std::vector<Int>& out) const {
        return values.GetStormPlots(id, out);
    }
    // Linux XP2 RVA 0x29749f0
    [[nodiscard]] std::vector<Int> GetStormPlots(const weather::Storm& site) const {
        return values.GetStormPlots(site);
    }
    // Linux XP2 RVA 0x2974950
    [[nodiscard]] Int GetPreviousStormDistanceFromPlot(Int plot) const {
        return values.GetPreviousStormDistanceFromPlot(plot);
    }
    // Linux XP2 RVA 0x2974b60
    [[nodiscard]] bool IsStormRevealed(const weather::Storm& site, Int player) const {
        return values.IsStormRevealed(site, player);
    }
    // Linux XP2 RVA 0x2974c40
    [[nodiscard]] bool HasHexSufferedStorm(Int plot) const {
        return values.HasHexSufferedStorm(plot);
    }

#if 0 // XP2 scaffold
// GameCore::Game::Climate::StormModel
public:
    // XP2 declaration 0x2730db0
    ~StormModel();
    // XP2 declaration 0x2c87c70
    int GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87c90
    int GetNumStorms() const;
    // XP2 declaration 0x2c87ca0
    int GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87cb0
    int GetNumActiveStorms() const;
    // XP2 declaration 0x2cb74e0
    const GameCore::Game::Climate::Storm * GetStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x2cb7480
    const GameCore::Game::Climate::Storm * GetActiveStormByIndex(int iStormIndex) const;
    // XP2 declaration 0x2c87cc0
    GameCore::RandomEventTypes GetActiveStormTypeAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c87cd0
    GameCore::StormID GetActiveStormIDAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c87cf0
    GameCore::StormID GetNextActiveStorm(const GameCore::StormID kID) const;
    // XP2 declaration 0x2c87d40
    bool IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2730d00
    StormModel();
    // No separate body
    StormModel(FAutoArchive &);
#endif // XP2 scaffold
};

struct DroughtModel {
    const weather::Manager& values;
    // Linux XP2 RVA 0x2974360
    [[nodiscard]] const weather::Drought* GetDroughtByID(Int id) const {
        return values.GetDroughtByID(id);
    }
    // Linux XP2 RVA 0x2974f00
    [[nodiscard]] bool HaveActiveDrought() const { return values.HaveActiveDrought(); }
    // Linux XP2 RVA 0x21d5d40
    [[nodiscard]] Int GetActiveDroughtTypeAtPlot(Int plot) const {
        return values.GetActiveDroughtTypeAtPlot(plot);
    }
    // Linux XP2 RVA 0x2974c20
    [[nodiscard]] Int GetPreviousDroughtDistanceFromPlot(Int plot) const {
        return values.GetPreviousDroughtDistanceFromPlot(plot);
    }
    // Linux XP2 RVA 0x2974c10
    [[nodiscard]] bool IsDroughtRevealed(const weather::Drought& site, Int player) const {
        return values.IsDroughtRevealed(site, player);
    }
    [[nodiscard]] bool IsDroughtRelatedImprovement(Int type, Int improvement,
                                                   const builder::World& rules) const;

#if 0 // XP2 scaffold
// GameCore::Game::Climate::DroughtModel
public:
    // XP2 declaration 0x2730da0
    ~DroughtModel();
    // XP2 declaration 0x2c87d80
    int GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87da0
    int GetNumDroughts() const;
    // XP2 declaration 0x2c87db0
    int GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2c87dc0
    int GetNumActiveDroughts() const;
    // No separate body
    const GameCore::Game::Climate::Drought * GetDroughtByIndex(int) const;
    // XP2 declaration 0x2cb7490
    const GameCore::Game::Climate::Drought * GetActiveDroughtByIndex(int iDroughtIndex) const;
    // XP2 declaration 0x2cb74b0
    const GameCore::Game::Climate::Drought * GetActiveDroughtAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2cb74c0
    GameCore::DroughtID GetActiveDroughtIDAtPlot(int iPlotIndex) const;
    // No separate body
    GameCore::DroughtID GetFirstActiveDrought() const;
    // No separate body
    GameCore::DroughtID GetNextActiveDrought(const GameCore::DroughtID) const;
    // XP2 declaration 0x2c87dd0
    uint GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // XP2 declaration 0x2cb74a0
    uint GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
    // No separate body
    bool IsDroughtRevealed(const GameCore::DroughtID, GameCore::PlayerTypes) const;
protected:
    // XP2 declaration 0x2730d10
    DroughtModel();
    // No separate body
    DroughtModel(FAutoArchive &);
#endif // XP2 scaffold
};

} // namespace c6::climate
