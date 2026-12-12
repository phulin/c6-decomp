#include "c6/weather.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using namespace c6;
using namespace c6::weather;
namespace re = c6::random_events;
using Plots = std::vector<Id>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Map grid{5, 5, false, false};
    plot_yield::Definitions defs{};
    plot_yield::Rules map{grid, defs};
    ResourceClimate resources{};
    climate::Manager atmosphere{resources, &map};
    re::Manager events{atmosphere};
    Manager w{events};
    world::RandomEvents world{};
    Random rng{};
    std::vector<std::pair<Id, Notice>> sent{};
    std::vector<Hash> reported{};

    Fixture() {
        defs.yields = {{1}, {2}, {3}};
        defs.features = {{1}, {2}};
        for (auto& tile : map.plots) tile.terrain = 0;
        events.weather = &w;
        events.alive_players = {2, 4};
        events.definitions = {
            {.type=0, .effect_operator=re::storm, .severity=2, .duration=3, .hexes=3,
             .spacing=6, .movement=1, .terrains={0}},
            {.type=1, .effect_operator=re::drought, .duration=3, .hexes=3, .spacing=4, .terrains={0}},
            {.type=2, .effect_operator=re::one_off, .duration=2, .hexes=1}
        };
        w.effects.notify = [&](Id player, const Notice& message) { sent.emplace_back(player, message); };
        w.effects.report = [&](Hash hash, Id, Id, Id, std::span<const Id>) { reported.push_back(hash); };
    }
};

void footprints() {
    Fixture f;
    auto& w = f.w;
    Plots plots{35};
    const auto all = [](Id) { return true; };
    check(!w.FindRequiredTilesAroundPlot(12, 0, all, plots) && plots.empty(), "empty count");
    check(w.FindRequiredTilesAroundPlot(12, 1, all, plots) && plots == Plots{12}, "just center");
    check(!w.FindRequiredTilesAroundPlot(0, 2, all, plots) && plots.empty(), "clipped outer ring");
    check(w.FindRequiredTilesAroundPlot(12, 3, all, plots) && plots == Plots{12, 17, 16},
          "first clockwise run");
    check(w.FindRequiredTilesAroundPlot(12, 7, all, plots) &&
          plots == Plots{12, 17, 11, 7, 6, 13, 16}, "complete inner disk order");
    check(w.FindRequiredTilesAroundPlot(12, 19, all, plots) && plots.size() == 19, "second disk");
    check(!w.FindRequiredTilesAroundPlot(12, 8, [](Id p){ return p != 6; }, plots) &&
          plots.empty(), "hole in inner disk");
    check(!w.FindRequiredTilesAroundPlot(12, 3, [](Id p) { return p == 12 || p == 17 || p == 13; },
          plots) && plots.empty(), "wrap branch compares size including center");
    check(w.FindRequiredTilesAroundPlot(12, 5, [](Id p) { return p != 11 && p != 6; }, plots)
          && plots == Plots{12, 7, 13, 17}, "wrap appends only first prefix tile");

    Storm site{0, 1, 12, 12, 2, 1};
    check(site.GetTurnEndPlot() == -1 && w.GetStormPlots(site) == Plots{12, 17, 16},
          "three-hex footprint independent of wind");
    f.events.definitions[0].hexes = 7;
    check(w.GetStormPlots(site) == Plots{12, 17, 13, 7, 6, 11, 16}, "all adjacent storm tiles");
    f.events.definitions[0].hexes = 19;
    const auto large = w.GetStormPlots(site);
    check(large.size() == 20 && std::ranges::count(large, 12) == 2, "axial revisit");
    site.active = false;
    check(w.GetStormPlots(site).empty(), "inactive footprint");
}

void selection() {
    Fixture f;
    auto& w = f.w;
    auto& rows = f.events.definitions;
    check(!w.IsTerrainValid(19, 1) && w.IsTerrainValid(0, 0) && !w.IsTerrainValid(0, 1) &&
          w.IsTerrainValid(2, 1), "terrain join");
    rows[2].features = {-1, 1};
    check(w.IsFeatureValid(2, 1) && !w.IsFeatureValid(2, -1) && !w.IsFeatureValid(9, 1),
          "unresolved feature join");
    auto& tile = f.map.plots[12];
    tile.feature = 1;
    check(!w.IsValidDroughtTile(1, 12) && w.IsValidOneOffTile(2, 12), "feature filter");
    rows[2].avoid_territory = true;
    tile.owner = 3;
    check(!w.IsValidOneOffTile(2, 12), "avoid territory");
    rows[2].avoid_territory = false;
    rows[2].target_cities = true;
    check(!w.IsValidOneOffTile(2, 12), "target city required");
    f.defs.districts = {{plot_yield::city_center}};
    plot_yield::DistrictState district{0};
    tile.district = &district;
    check(w.IsValidOneOffTile(2, 12) && w.ScoreOneOffPlot(2, 12, 1) == 1 &&
          w.ChooseOneOffStartPlot(2, f.rng) == 12 && f.rng.calls == 1, "single city draw");
    tile.impassable = true;
    check(w.ChooseOneOffStartPlot(2, f.rng) == -1 && f.rng.calls == 1, "no target");
    rows[2].global = true;
    const OneOff site{2, 1, -1, 1};
    check(w.ChooseOneOffStartPlot(2, f.rng) == 0 && f.rng.calls == 1 &&
          w.ComputeOneOffPlots(site, -1).size() == 25, "global skips selection");
    tile.feature = -1;
    tile.river = true;
    check(!w.IsValidDroughtTile(1, 12), "river");
    tile.river = false;
    w.coastal_land.insert(12);
    check(!w.IsValidDroughtTile(1, 12), "coast");
    w.coastal_land.clear();
    check(w.IsValidDroughtTile(1, 12) && w.ScoreDroughtPlot(1, 12, 3, 4) == 5 &&
          w.ScoreStormPlot(0, 12, 1, 6) == 7, "drought ignores passability");
    check(w.ChooseDroughtStartPlot(1, f.rng) == 17 && f.rng.seed == 0xd3dc167e, "interior scan");
    rows[0].hexes = 1;
    check(w.ChooseStormStartPlot(0, f.rng) == -1 && f.rng.calls == 2, "storm requires zero tiles");
    rows[0].hexes = 3;
    w.storms.push_back({0, 1, 10, 12, 3, 1, {10, 12}, {6, 12}});
    w.droughts.push_back({1, 1, 7, 4, 7, 1, {7, 13}});
    check(w.GetPreviousStormDistanceFromPlot(12) == 0 &&
          w.GetPreviousDroughtDistanceFromPlot(12) == 1 &&
          w.ScoreStormPlot(0, 12, 1, 6) == 1 && w.ScoreDroughtPlot(1, 13, 1, 4) == 1,
          "spacing uses turn end");
    check(w.ChooseStormStartPlot(0, f.rng) == 16 && f.rng.seed == 0xa70427df,
          "positive scores are sampled uniformly");
    check(w.HasHexSufferedStorm(12) && !w.IsValidDroughtTile(1, 12), "storm excludes drought");
}

void winds_and_names() {
    Fixture f;
    auto& w = f.w;
    check(w.GetPlotLatitude(12) == -18 && w.GetPlotLatitude(21) == 54, "latitude");
    w.vertical_wrap_only = true;
    check(w.GetPlotLatitude(21) == -54, "vertical cylinder");
    w.vertical_wrap_only = false;
    w.winds = {{0, -17, 90, 80}, {1, -18, -18, 1}, {4, -90, -18, 3}};
    check(w.GetStormDirection(12, f.rng) == 1 && w.GetStormDirection(12, f.rng) == 4,
          "latitude inclusive, ordered weighted selection");
    w.winds = {{1, -90, 90, 1}};
    f.map.plots[13].terrain = 1;
    Id moves = 1;
    check(w.GetNextStormPlot(0, 12, moves, f.rng) == -1 && moves == 1, "invalid costs two");
    moves = 2;
    check(w.GetNextStormPlot(0, 12, moves, f.rng) == 13 && moves == 0 &&
          w.GetNextStormPlot(0, 13, moves, f.rng) == -1 && f.rng.calls == 5,
          "candidate drawn even when exhausted");
    check(w.GetNextStormPlot(0, 14, moves, f.rng) == -1 && f.rng.calls == 5, "no neighbor");
    check(w.GetStormNearestPlayer(12) == -1 && w.GetStormName(12, f.rng).empty(), "no major");
    w.continent_names[12] = "West";
    check(w.GetDroughtName(12) == "West", "continent fallback");
    w.alive_majors = {4, 2};
    w.starts = {{4, 11}, {2, 13}};
    check(w.GetStormNearestPlayer(12) == 4, "start tie");
    f.map.cities = {{{2, 1}, 11}, {{4, 2}, 13}};
    w.city_names = {{11, "North"}, {13, "East"}};
    check(w.GetStormNearestPlayer(12) == 4 && w.GetDroughtName(12) == "North" &&
          w.GetOneOffName(12) == "North", "major vs all player tie");
    f.map.plots[12].owner = 2;
    w.effects.citizen_name = [&](Id player, Random& rng) {
        check(&rng == &f.rng && player == 2, "owner and shared gameplay");
        rng.Get(1);
        return "Storm";
    };
    check(w.GetStormName(12, f.rng) == "Storm" && f.rng.calls == 6, "name selection");
}

void yield_drops() {
    Fixture f;
    auto& m = f.events;
    auto& values = f.map.features;
    values.fallback = {1, 0, -1};
    values.changes[12] = {3, 0, -1};
    check(!m.ComputePlotYieldDrop(-1, 0, 100, f.rng) &&
          !m.ComputePlotYieldDrop(12, 0, 0, f.rng) &&
          !m.ComputePlotYieldDrop(12, 2, 60, f.rng) && f.rng.calls == 0, "rejected drop");
    check(m.ComputePlotYieldDrop(12, 0, 50, f.rng) == 2 &&
          m.ComputePlotYieldDrop(12, 0, 50, f.rng) == 1, "stochastic rounding");
    m.effects.visible = [](Id) { return true; };
    std::vector<Id> reported;
    m.effects.report_yield = [&](Id plot, Id yield, Id delta) {
        reported.push_back(values.GetPlotYield(plot, yield));
        reported.push_back(delta);
    };
    m.RemovePlotYield(13, 0, 2);
    check(values.GetPlotYield(13, 0) == -1 && values.fallback[0] == 1, "sparse copy");
    check(m.DropAllYields(12, 120, f.rng) == 3 && f.rng.calls == 3 &&
          f.rng.seed == 0xa70427df && values.GetPlotYield(12, 0) == 0 &&
          values.GetPlotYield(12, 2) == -1 && reported == Plots{1, -2, 3, -3},
          "clamped chance still rolls and reports before subtraction");
}

void storm_effects() {
    Fixture f;
    auto& w = f.w;
    auto& row = f.events.definitions[0];
    row.damage = {{1, 0, 0, 1, 1, 100}, {2, 100, 0, 2}, {3, 100, 0, {}, 0}};
    row.yields = {{-1, -1, 100}, {0, -1, 200, false, 3}};
    f.map.plots[12].owner = 2;
    f.map.plots[17].terrain = 15;
    f.map.plots[16].impassable = true;
    f.atmosphere.lowlands = {{1, 12}};
    Storm site{0, 1, 12, 12, 0, 1};
    Id fertility = 2;
    Damage damage{1, 2, 3};
    f.events.effects.deal_damage = [&](Id id, Id plot, re::DamageByPlayer& players, Random& rng) {
        check(id == 1 && plot == 12 && rng.calls == 1, "lowland override");
        players[2] = {1, 2, 3};
        players[19].tiles = 300;
    };
    Id signals = 0;
    f.events.effects.damage_signal = [&](Id type, const re::DamageByPlayer& players) {
        if (!signals++) check(type == 0 && players.at(2).fertility == 1, "owner fertility signal");
    };
    w.ApplyStormEffects(site, 50, 2, damage, fertility, f.rng);
    check(damage.tiles == 2 && damage.population == 4 && damage.units == 6 && fertility == 3 &&
          f.rng.calls == 4 && site.affected == Plots{12, 17, 16} &&
          f.map.features.GetPlotYield(12, 0) == 3, "damage window, land yields and roster sum");
    w.ApplyStormEffects(site, 100, 2, damage, fertility, f.rng);
    check(signals == 2 && f.rng.calls == 4, "no duplicate draws");
    row.damage.clear();
    f.atmosphere.halt_storm_fertility = true;
    f.atmosphere.fertility_removal_chance = 100;
    site.affected.clear();
    w.ApplyStormEffects(site, 100, 3, damage, fertility, f.rng);
    check(fertility == 0 && f.rng.calls == 5 && !f.map.features.GetPlotYield(12, 0), "loss branch");
}

void storms() {
    Fixture f;
    auto& w = f.w;
    w.winds = {{1, -90, 90, 10}};
    auto& row = f.events.definitions[0];
    row.hexes = 1;
    row.yields = {{0, -1, 100}};
    f.events.ApplyEvent(f.world, {0}, 4, f.rng);
    check(f.events.history.front().start_plot == -1 && f.events.history.front().end_turn == 7 &&
          !w.HaveActiveStorm() && f.rng.calls == 0, "rejected start still enters history");
    w.alive_majors = {4, 2};
    w.effects.revealed = [](Id player, Id p) { return player == 4 && p >= 11; };
    f.events.ApplyEvent(f.world, {.type=0, .plot=11}, 4, f.rng);
    check(w.HaveActiveStorm() && w.active_storms == Plots{0} && w.storms.front().affected.empty() &&
          f.events.history[1].direction == 1 && f.events.history[1].fertility_added == 1 &&
          f.rng.calls == 2 && f.sent.at(0).second.notification == 0xe90d955a,
          "trigger edits temporary and fills history");
    auto& site = w.storms.front();
    check(w.GetActiveStormAtPlot(11) == &site && !w.GetActiveStormAtPlot(12) &&
          w.IsStormRevealed(site, 4) && !w.IsStormRevealed(site, 2), "visibility");
    w.SendNotification(site, 5, {1, 2, 3}, -2);
    check(f.sent.size() == 2 && f.sent.back().second.notification == 0x64ef5109 &&
          f.sent.back().second.fertility == -2, "continuing storm notice");
    f.events.history.push_back(f.events.history[1]);
    site.direction = 4;
    w.MoveActiveStorms(5, f.rng);
    check(site.current_plot == 12 && site.direction == 1 && site.affected == Plots{12} &&
          f.events.history[1].current_plot == 12 && f.events.history[2].current_plot == 11 &&
          f.events.history[1].fertility_added == 2 && f.rng.calls == 6, "first matching history");
    w.MoveActiveStorms(6, f.rng);
    check(!site.active && !w.HaveActiveStorm() && w.HasHexSufferedStorm(13) &&
          site.endpoints == Plots{11, 12, 13} && f.sent.back().second.notification == 0x2e409db0 &&
          f.reported == std::vector<Hash>{0x13b135e4, 0xe869c8ff, 0x21e62149, 0x21e62149, 0xfee911d7} &&
          f.rng.calls == 10 && f.rng.seed == 0x20da7756 && f.events.history[1].fertility_added == 2 &&
          f.events.history[1].end_turn == 7, "half strength last move, original end turn preserved");
    w.active_storms = {0, 1};
    w.SetStormInactive(0);
    w.SetStormInactive(1);
    check(w.active_storms == Plots{1}, "invalid storm ID retained");
}

void droughts() {
    Fixture f;
    auto& w = f.w;
    f.events.economic = Economic{150};
    f.events.definitions[1].damage = {{4, 100, 0, 0, 0, 0}};
    f.events.effects.deal_damage = [&](Id, Id, re::DamageByPlayer& players, Random&) {
        ++players[4].tiles;
    };
    f.atmosphere.lowlands = {{1, 12}};
    f.map.features.changes[12] = {4, 0, 0};
    f.atmosphere.fertility_removal_chance = 100;
    w.alive_majors = {2, 4};
    w.effects.revealed = [](Id p, Id plot) { return p == 2 && plot == 17; };
    Drought example{1, 7, 12, 11, 12, 1};
    check(example.GetTurnEndPlot() == -1 &&
          w.ComputeDroughtPlots(example) == Plots{12, 17, 16}, "computed drought");
    example.plots = {12};
    Damage damage;
    Id fertility = 0;
    w.ApplyDroughtEffects(example, 7, damage, fertility, f.rng);
    check(damage.tiles == 1 && fertility == -4 && f.rng.calls == 2, "no lowland override");
    f.events.ApplyEvent(f.world, {.type=1, .plot=12}, 7, f.rng);
    const auto& site = w.droughts.at(0);
    check(w.HaveActiveDrought() && site.end_turn == 11 && f.events.history.front().end_turn == 11 &&
          site.GetTurnEndPlot() == 16 && site.current_plot == 12 &&
          f.map.climate.GetActiveDroughtTypeAtPlot(17) == 1 && f.events.history[0].damage.tiles == 3 &&
          f.sent.size() == 1 && f.sent.back().second.notification == 0xaaebfd2a, "shared drought");
    check(w.IsDroughtRevealed(site, 2) && !w.IsDroughtRevealed(site, 4), "any revealed plot");
    w.SendNotification(site, 8, {}, -1);
    check(f.sent.back().second.plot == 16 && f.sent.back().second.remaining == 3, "last tile notice");
    w.CheckForEndingDroughts(10);
    check(w.HaveActiveDrought() && f.rng.calls == 5, "no recurring damage");
    w.CheckForEndingDroughts(11);
    check(!w.HaveActiveDrought() && !site.active && !w.IsDroughtRevealed(site, 2) &&
          f.sent.back().second.notification == 0x14d54449 && f.reported.back() == 0xa5168c8e &&
          f.map.climate.GetActiveDroughtTypeAtPlot(17) == -1, "expiry updates plot queries");
    f.events.ApplyEvent(f.world, {.type=1, .plot=0}, 12, f.rng);
    w.CheckForEndingDroughts(20);
    check(w.active_droughts == Plots{1} && w.droughts[1].plots.empty(), "empty target cannot expire");
    w.SetDroughtInactive(1);
    check(!w.HaveActiveDrought(), "explicit drought removal");
}

void one_offs() {
    Fixture f;
    auto& w = f.w;
    auto& row = f.events.definitions[2];
    row.yields = {{0, 1, 0, true, 3, 0}, {1, -1, 100, false, 2, 1}};
    row.damage = {{1, 0, 0, 0, {}, 100}};
    row.improvements = {-1, 3, 4};
    f.atmosphere.lowlands = {{2, 12}};
    f.events.effects.deal_damage = [&](Id, Id plot, re::DamageByPlayer& players, Random&) {
        check(f.map.plots[plot].feature == 1, "feature before damage");
        ++players[4].units;
    };
    OneOff site{2, 3, 12, 0, {12}};
    check(w.ComputeOneOffPlots(site, 12) == Plots{12}, "one-off footprint");
    Damage damage;
    Id fertility = 0;
    w.ApplyOneOffEffects(site, 3, damage, fertility, f.rng);
    check(fertility == 2 && f.map.features.GetPlotYield(12, 0) == 3 &&
          f.map.plots[12].improvement == 3 && damage.units == 1 && f.rng.calls == 2,
          "yield equality, feature replacement, lowland and first placement");
    w.notices = {{2, 50, 0, 1, 1}};
    w.nonreplaceable_features = {1};
    row.yields[0].percentage = 100;
    f.events.ApplyEvent(f.world, {.type=2, .plot=12}, 3, f.rng);
    check(w.active_one_offs == Plots{0} && w.pending.at(0).fertility == 1 &&
          f.events.history[0].fertility_added == 1 && f.events.history[0].damage.units == 1 &&
          f.reported == std::vector<Hash>{0xec289c5b, 0xd109a8fc, 0xd548fc58, 0xe869c8ff},
          "stored one-off, blocked replacement and report order");
    w.DoActiveOneOffs(4, f.rng);
    check(w.pending.front().fertility == 3 && w.pending.front().damage.units == 2 &&
          f.map.features.GetPlotYield(12, 1) == 2 && f.events.history[0].fertility_added == 1,
          "continuation leaves history unchanged");
    w.DoActiveOneOffs(5, f.rng);
    check(w.active_one_offs.empty() && f.rng.calls == 6 && f.rng.seed == 0xc21f1c8a, "expiry");
    w.active_one_offs = {0};
    w.SetOneOffInactive(0);
    check(w.active_one_offs.empty() && w.one_offs.size() == 1, "keep historical site");
}

void notifications() {
    Fixture f;
    auto& w = f.w;
    w.notices = {{2, 50, 1, 1, 1}, {3, 60}};
    f.events.definitions.push_back({.type=3, .effect_operator=re::solar_flare, .global=true});
    w.alive_majors = {4, 2};
    w.effects.revealed = [](Id player, Id plot) { return player == 2 && plot == 13; };
    w.SendNotification(OneOff{2, 3, 11, 0, {11}}, 3, {}, 5);
    check(w.pending.empty(), "minimum turn");
    for (Id plot : {11, 13, 12}) w.SendNotification(OneOff{2, 3, plot, 0, {plot}}, 4, {1, 2, 3}, 4);
    w.SendNotification(OneOff{2, 3, 13, 0, {13}}, 5, {}, 9);
    w.SendNotification(OneOff{3, 3, 11, 0, {0, 1}}, 3, {}, 9);
    check(w.pending.size() == 3 && w.pending[1].damage.tiles == 2 &&
          w.pending[1].damage.units == 6 && w.pending[2].plot == 0, "last matching group");
    w.pending.push_back({12, 99});
    w.continent_names[13] = "South";
    w.SendNotifications(4);
    check(w.pending.empty() && f.sent.size() == 3 && f.sent[0].first == 2 &&
          f.sent[0].second.fertility == 8 && f.sent[0].second.name == "South" &&
          f.sent[1].first == 4 && f.sent[2].first == 2 && f.sent[2].second.plot == -1 &&
          f.sent[1].second.notification == 60 && f.rng.calls == 0, "delivery and clear");
    w.SendNotifications(5);
    check(f.sent.size() == 3, "empty queue");
}

void continuation() {
    Fixture f;
    auto& w = f.w;
    HistoricalEvent record;
    record.start_turn = 5;
    f.atmosphere.events.push_back({3, 420, 13, 0});
    f.events.definitions.push_back({3, climate::sea_level});
    w.TriggerEvent({3}, record, f.rng);
    check(f.atmosphere.last_sea_level_points == 13 && f.rng.calls == 0, "shared sea dispatch");
    f.events.ApplyEvent(f.world, {3}, 5, f.rng);
    check(f.events.history.back().start_plot == -1, "sea event stays location free");
    w.TriggerEvent({.type=0, .plot=12}, record, f.rng);
    check(record.start_plot == 12 && record.direction == -1, "direct storm trigger");
    f.events.definitions[1].duration = 1;
    w.TriggerEvent({.type=1, .plot=12}, record, f.rng);
    for (Hash op : {re::fire, re::meteor_shower, re::comet_strike, re::solar_flare, re::one_off}) {
        f.events.definitions[2].effect_operator = op;
        w.TriggerEvent({.type=2, .plot=13}, record, f.rng);
    }
    check(w.active_one_offs.size() == 5 && w.active_droughts.size() == 1, "operator dispatch");
    Plots order;
    w.effects.report = [&](Hash hash, Id, Id, Id, std::span<const Id> path) {
        if (hash == 0xa5168c8e) order.push_back(1);
        if (hash == 0x21e62149 && path.empty()) order.push_back(2);
    };
    f.events.effects.damage_signal = [&](Id type, const re::DamageByPlayer&) { order.push_back(type+1); };
    w.ContinueEvents(6, f.rng);
    check(order == Plots{1, 2, 3, 3, 3, 3, 3} && f.rng.calls == 0, "ordered continuation");
    w.ContinueEvents(7, f.rng);
    check(!w.HaveActiveStorm() && w.active_one_offs.empty(), "snapshot expiry");
}

} // namespace

int main() {
    try {
        footprints();
        selection();
        winds_and_names();
        yield_drops();
        storm_effects();
        storms();
        droughts();
        one_offs();
        notifications();
        continuation();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
