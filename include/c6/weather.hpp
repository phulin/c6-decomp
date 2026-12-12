#pragma once

#include "c6/random_events.hpp"

#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace c6::weather {

using random_events::Damage;
using random_events::HistoricalEvent;
using random_events::Hash;
using world::Id;
using world::PossibleEvent;

struct Storm {
    Id type, start_turn, start_plot, current_plot, direction, severity;
    std::vector<Id> endpoints{}, affected{};
    std::string name{};
    bool active = true;
    [[nodiscard]] Id GetTurnEndPlot() const;
};

struct Drought {
    Id type, start_turn, start_plot, end_turn, current_plot, severity;
    std::vector<Id> plots{};
    std::string name{};
    bool active = true;
    // Projection into the shared plot-yield manager, assigned at registration.
    std::optional<std::size_t> yield_index{};
    [[nodiscard]] Id GetTurnEndPlot() const;
};

struct OneOff {
    Id type, start_turn, start_plot, severity;
    std::vector<Id> plots{};
    std::string name{};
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
    std::vector<Storm> storms{};
    std::vector<Drought> droughts{};
    std::vector<OneOff> one_offs{};
    std::vector<Id> active_storms{}, active_droughts{}, active_one_offs{};
    std::vector<NoticeRule> notices{};
    std::vector<Pending> pending{};
    std::vector<Wind> winds{};
    Id top_latitude = 90, bottom_latitude = -90;
    bool vertical_wrap_only = false, generating = false;
    std::set<Id> coastal_land{}, nonreplaceable_features{};
    std::vector<Id> alive_majors{};
    std::map<Id, Id> starts{};
    std::map<Id, std::string> city_names{}, continent_names{}; // By plot.
    Effects effects{};

    [[nodiscard]] bool HaveActiveStorm() const;
    [[nodiscard]] bool HaveActiveDrought() const;
    [[nodiscard]] std::vector<Id> GetStormPlots(const Storm&) const;
    [[nodiscard]] const Storm* GetActiveStormAtPlot(Id plot) const;
    [[nodiscard]] Id GetPreviousStormDistanceFromPlot(Id plot) const;
    [[nodiscard]] Id GetPreviousDroughtDistanceFromPlot(Id plot) const;
    [[nodiscard]] bool IsStormRevealed(const Storm&, Id player) const;
    [[nodiscard]] bool IsDroughtRevealed(const Drought&, Id player) const;
    [[nodiscard]] bool HasHexSufferedStorm(Id plot) const;
    void SetStormInactive(Id id);
    void SetDroughtInactive(Id id);
    void SetOneOffInactive(Id id);

    [[nodiscard]] bool IsTerrainValid(Id type, Id terrain) const;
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
};

} // namespace c6::weather
