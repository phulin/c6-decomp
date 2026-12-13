#include "c6/history.hpp"

#include "c6/archaeology.hpp"
#include "c6/capabilities.hpp"
#include "c6/contact.hpp"
#include "c6/player_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/teleport_operations.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::history;
namespace init = c6::initialization;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : test::ConstructionFixture {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    capabilities::Manager caps;
    VariantKeys keys;
    TrainingDistricts districts{map, {}};
    teleport_operations::World lookup{world, districts};
    diplomacy::DiplomaticRelations relations{5};
    diplomacy::PlayerDiplomacy players[5];
    requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    Manager history{ages, lookup, queries};
    const std::vector<Moment>& list = history.GetMomentList();
    init::GameSignals& signals = game.GetSignals();
    plot_yield::DistrictState center{0, true};
    Fixture() {
        config.eras = {{1001, 1}, {1002, 0}, {1003, 2}, {1004, 1}};
        config.start_era = 1002;
        game.allocation = {2, 1, 0, 3, 4};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            config.slots[id].level = id == 4 ? contact::minor : init::major;
            processor.players[id].valid = processor.players[id].alive = true;
            players[id].player = id;
            relations.players[id] = &players[id];
        }
        game.InitializeLists();
        processor.turn = 12;
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(1717);
        map_rng.Initialize(9191);
        city.name = "North";
    }
    void verify_rng() const {
        check(gameplay.calls == 0 && gameplay.seed == 1717 && map_rng.calls == 0 &&
              map_rng.seed == 9191, "history consumed randomness");
    }
    void define(std::initializer_list<Hash> types) {
        for (auto type : types) history.definitions[type].era_score = 1;
    }
    const Map::Plot* set_city(PlotCoord where, Id owner, Hash id) {
        const auto* point = map.GetPlot(where);
        auto& tile = yields.plots.at(point->index);
        tile.owner = owner;
        tile.city_id = id;
        tile.district = &center;
        return point;
    }
};

void moments() {
    Fixture f;
    Moment empty;
    check(empty.GetType() == UINT32_MAX && empty.GetActingPlayerID() == -1 &&
          empty.GetActionPlot() == init::invalid && empty.GetTurn() == -1 && empty.GetGameEra() == -1 &&
          empty.GetID() == -1 && !empty.era_score && !empty.commemorated && empty.extra.empty() &&
          empty.GetCityName().empty(), "default fields");
    Moment m(55, 1, {3, 4});
    check(m.GetType() == 55 && m.GetActingPlayerID() == 1 && m.GetActionPlot() == PlotCoord{3, 4} &&
          m.GetID() == -1 && m.GetGameEra() == -1 && m.GetTurn() == -1, "event fields");
    m.SetID(13);
    m.SetEraScore(-6);
    m.SetHasEverBeenCommemorated(true);
    m.SetCityName("Town");
    auto name = m.GetCityName();
    m.SetCityName("East");
    m.SetGameData(&f.ages);
    m.SetGameData(nullptr);
    check(m.GetID() == 13 && m.era_score == -6 && m.commemorated && name == "Town" &&
          m.GetCityName() == "East" && m.GetGameEra() == 0 && m.GetTurn() == 12, "moment setters");
    m.SetExtraData(UINT32_MAX, 2);
    m.SetExtraData(6, 5);
    m.SetExtraData(6, 8);
    m.SetExtraData(11, -1);
    m.SetExtraData(11, 7);
    check(m.extra == decltype(m.extra){{6, 5}, {11, -1}, {11, 7}} && m.GetExtraData(11) == -1,
          "first matching extra, sentinel permits appending");
    f.verify_rng();
}

void recording() {
    Fixture f;
    auto& h = f.history;
    auto& rule = h.definitions[42];
    check(h.GetEraScore(42, 0) == 0 && h.GetEraScore(43, 0) == 0, "missing score or row");
    rule.era_score = 3;
    f.scores.ChangeExtraScorePerPrideMoment(0, 2);
    f.scores.SetMinScoreForExtraEraScore(0, 4);
    check(h.GetEraScore(42, 0) == 3, "bonus below threshold");
    f.scores.SetMinScoreForExtraEraScore(0, 3);
    check(h.GetEraScore(42, 0) == 5 && h.GetEraScore(42, 1) == 3, "inclusive bonus and owner");
    rule.era_score = INT32_MAX;
    check(h.GetEraScore(42, 0) == INT32_MIN + 1, "score wraps");
    rule.era_score = 3;
    f.set_city(f.city.GetLocation(), 0, 42);
    Moment m(42, 0, f.city.GetLocation());
    m.SetExtraData(46, 1);
    h.Initialize(f.keys);
    check(f.keys == VariantKeys{{0xa63970dd, {}}, {0x68081e66, {}}} &&
          !f.signals.improvement_destroyed_by_unit.Empty() && !f.signals.player_levy_military.Empty(),
          "variant keys then live subscriptions");
    std::string log;
    auto remove = f.signals.moment_recorded.Subscribe([&](Id id, Hash type, Id actor) {
        check(id == 0 && actor == 0 && type == 42 && h.GetMomentByID(id)->era_score == 5 &&
              !f.scores.GetPlayerCurrentScore(0), "append before signal and score");
        log += 'M';
    });
    h.report = [&](Hash event, Id id, Hash type) {
        check(event == 0x4710f1a4 && id == 0 && type == 42, "report fields");
        log += 'R';
    };
    f.scores.report = [&](Id actor, Id score) {
        check(actor == 0 && score == 5, "score report");
        log += 'S';
    };
    h.HandleMoment(m);
    check(log == "MRS" && f.scores.current[0].points.at(0) == 5 && m.GetID() == 0 &&
          m.GetCityName() == "North" && m.GetTurn() == 12 && m.GetGameEra() == 0, "recording order");
    m.SetCityName("Elsewhere");
    check(h.GetMomentList().size() == 1 && h.GetMomentByID(0)->GetCityName() == "North",
          "stored independent copy");
    remove();
    h.report = {};
    Dispatcher dispatcher{h};
    check(dispatcher.HasMoment(42, -1) && dispatcher.HasMoment(42, 0) &&
          !dispatcher.HasMoment(42, 1) && !dispatcher.HasMoment(41, 0) &&
          dispatcher.HasMomentWithData(42, 46, 1, -1) && dispatcher.HasMomentWithData(42, 55, -1, 0) &&
          !dispatcher.HasMomentWithData(42, 46, 1, 1) && !dispatcher.HasMomentWithData(42, 46, 9, 0) &&
          dispatcher.HasMomentWithActionPlot(42, f.city.GetLocation(), -1) &&
          !dispatcher.HasMomentWithActionPlot(42, f.city.GetLocation(), 1) &&
          !dispatcher.HasMomentWithActionPlot(42, {5, 5}, 0), "dispatcher queries");
    f.ages.choices[1].compliments = {0};
    f.ages.effects.complimented = [&](Id id, Id type, Id player, Id actor) {
        check(!id && type == 42 && player == 1 && !actor, "live compliment");
        log += 'C';
    };
    f.ages.ComplimentPrideMoment(1, 0);
    check(log == "MRSC", "compliment used manager");
    rule.era_score = -3;
    dispatcher.HandleMoment(m);
    check(m.id == 1 && m.city_name == "Elsewhere" && f.list[1].era_score == -3 &&
          f.scores.GetPlayerCurrentScore(0) == 5 && log == "MRSC", "negative score only stored");
    Moment blank(42, 0, init::invalid);
    rule.era_score.reset();
    dispatcher.HandleMoment(blank);
    check(blank.id == 2 && blank.era_score == 0 && !dispatcher.HasMomentWithActionPlot(42, init::invalid, 0),
          "missing score still recorded, invalid plot never matches");
    h.EditMomentByID(1)->SetID(18);
    check(!h.GetMomentByID(1) && h.GetMomentByID(18) == &f.list[1] && h.EditMomentByID(18) == &f.list[1] &&
          !h.GetMomentByID(-1) && !h.EditMomentByID(9), "ID fallback search and misses");
    h.Reset();
    check(f.list.empty() && f.signals.players_met.Empty() && !f.signals.building_constructed.Empty(),
          "reset clears history and direct handles only");
    h.HandleMoment(blank);
    check(!blank.id && f.scores.GetPlayerCurrentScore(0) == 5, "reset restarts IDs only");
    h.Uninitialize();
    check(f.list.empty() && f.signals.building_constructed.Empty(), "shutdown includes registry dispatchers");
    f.verify_rng();
}

void rejection() {
    Fixture f;
    auto& h = f.history;
    auto& rule = h.definitions[42];
    rule.era_score = 1;
    Moment m(42, 0, {3, 3});
    f.game.capability_manager = nullptr;
    h.HandleMoment(m);
    f.game.capability_manager = &f.caps;
    f.caps.Initialize(capabilities::Rules{{subscription_capability}});
    h.SubscribeToSignals();
    check(!f.signals.players_met.Empty(), "subscription gate independent");
    h.HandleMoment(m);
    f.caps.Initialize(capabilities::Rules{{capability}});
    h.UnsubscribeFromSignals();
    check(!f.signals.players_met.Empty(), "unsubscribe capability gate");
    f.caps.Initialize(capabilities::Rules{{subscription_capability}});
    h.UnsubscribeFromSignals();
    f.caps.Initialize(capabilities::Rules{{capability}});
    h.SubscribeToSignals();
    check(f.signals.players_met.Empty(), "record permission alone does not subscribe");
    m.actor = -1;
    h.HandleMoment(m);
    m.actor = 4;
    h.HandleMoment(m);
    m.actor = 0;
    f.game.game_attached = false;
    Dispatcher{h}.HandleMoment(m);
    h.HandleMoment(m);
    f.game.game_attached = true;
    m.type = 12;
    h.HandleMoment(m);
    m.type = 42;
    f.ages.configuration_present = false;
    h.HandleMoment(m);
    f.ages.configuration_present = true;
    rule.minimum = 2;
    h.HandleMoment(m);
    rule.minimum = 3;
    h.HandleMoment(m);
    rule.minimum = 0;
    rule.maximum = 1;
    h.HandleMoment(m);
    rule.maximum = 0;
    rule.obsolete = 1002;
    h.HandleMoment(m);
    f.config.start_era = 1003;
    h.HandleMoment(m);
    check(m.id == -1 && m.turn == -1 && !m.era_score && f.list.empty() &&
          f.scores.GetPlayerCurrentScore(0) == 0, "rejected events do not mutate");
    rule.obsolete = 1001;
    f.config.start_era = 1002;
    rule.repeat_turn_cooldown = 2;
    f.people.economic = Economic(150);
    h.HandleMoment(m);
    check(!m.id, "inclusive bounds and start before obsolete");
    Moment other(42, 1, init::invalid);
    h.HandleMoment(other);
    f.game.SetCurrentGameTurn(15);
    Moment retry(42, 0, {1, 1});
    h.HandleMoment(retry);
    check(other.id == 1 && retry.id == -1 && f.list.size() == 2, "cooldown includes scaled boundary");
    f.game.SetCurrentGameTurn(16);
    h.HandleMoment(retry);
    check(retry.id == 2 && f.scores.GetPlayerCurrentScore(0) == 2, "first turn past cooldown");
    rule.repeat_turn_cooldown = 0;
    h.HandleMoment(retry);
    check(retry.id == 3, "zero cooldown allows same turn");
    f.verify_rng();
}

void contacts() {
    Fixture f;
    auto& h = f.history;
    f.define({0x30a05382, 0x3cf13636, 0xca271f14});
    h.OnPlayersMet(-1, 0);
    h.OnPlayersMet(1, 4);
    f.config.world_builder = true;
    h.OnPlayersMet(1, 0);
    f.config.world_builder = false;
    h.world_builder_generating = true;
    h.OnPlayersMet(1, 0);
    h.world_builder_generating = false;
    f.game.game_attached = false;
    h.OnPlayersMet(1, 0);
    f.game.game_attached = true;
    check(f.list.empty(), "missing player, minor, world builder and detached");
    auto remove = h.SubscribePlayersMet();
    diplomacy::Manager sessions;
    contact::Manager contacts{f.game, f.relations, sessions, 4};
    contacts.Meet(0, 2, nullptr, visibility::no_source);
    contacts.Meet(0, 2, nullptr, visibility::no_source);
    check(f.list.size() == 2 && f.list[0].actor == 0 && f.list[1].actor == 2 &&
          f.list[0].type == 0x30a05382 && f.list[1].type == 0x30a05382 &&
          f.list[0].GetExtraData(other_player) == 2 && f.list[1].GetExtraData(other_player) == 0 &&
          !f.list[0].location.IsValid(), "mutual ordinary contact in signal order");
    remove();
    contacts.Meet(1, 2, nullptr, visibility::no_source);
    contacts.Meet(1, 3, nullptr, visibility::no_source);
    contacts.Meet(0, 3, nullptr, visibility::no_source);
    check(f.list.size() == 2, "unsubscribed contact");
    h.SubscribeToSignals();
    contacts.Meet(1, 0, nullptr, visibility::no_source);
    check(f.list.size() == 4 && f.list[2].type == 0xca271f14 && f.list[3].type == 0xca271f14 &&
          f.list[2].actor == 1 && f.list[3].actor == 0, "both first to meet every major");
    h.OnPlayersMet(2, 0);
    check(f.list[4].type == 0x30a05382 && f.list[5].type == 0x3cf13636, "second actor only complete");
    contacts.Meet(2, 3, nullptr, visibility::no_source);
    check(f.list[6].type == 0x3cf13636 && f.list[7].type == 0x3cf13636 &&
          f.scores.GetPlayerCurrentScore(0) == 3 && f.scores.GetPlayerCurrentScore(3) == 1,
          "third party complete, subsequent pair receives later award");
    f.verify_rng();
}

void camps() {
    Fixture f;
    auto& h = f.history;
    f.define({0xcc33031a, 0xe1a9060b});
    f.builder.definitions.resize(2);
    f.builder.definitions[0].camp = true;
    auto& unit = f.grants.State(0).units.try_emplace(7, 0, 3, 7u).first->second;
    unit.operations.location = {6, 6};
    f.game.players[0].era = 2;
    h.OnImprovementDestroyedByUnit(0, nullptr);
    h.OnImprovementDestroyedByUnit(1, &unit);
    unit.owner = 6;
    h.OnImprovementDestroyedByUnit(0, &unit);
    unit.owner = 0;
    f.game.game_attached = false;
    h.OnImprovementDestroyedByUnit(0, &unit);
    f.game.game_attached = true;
    check(f.list.empty(), "absent unit, ordinary improvement or detached");
    const auto* owned = f.set_city({5, 6}, 0, 42);
    const auto* foreign = f.set_city({7, 6}, 1, 3);
    const auto* farther = f.set_city({12, 6}, 0, 21);
    NotificationTarget result;
    h.VisitCampNeighbor(nullptr, 0, result);
    h.VisitCampNeighbor(foreign, 0, result);
    h.VisitCampNeighbor(f.p, 0, result);
    check(result.IsInvalid(), "only own city qualifies");
    h.VisitCampNeighbor(owned, 0, result);
    h.VisitCampNeighbor(farther, 0, result);
    check(result == NotificationTarget{0, 2, 42}, "first qualifying city retained");
    auto remove = h.SubscribeImprovementDestroyedByUnit();
    f.signals.improvement_destroyed_by_unit.Emit(0, &unit);
    check(f.list.size() == 1 && f.list[0].type == 0xcc33031a &&
          f.list[0].GetExtraData(player_era) == 2 && f.list[0].era == 0 &&
          f.list[0].city_name == "North" && f.list[0].location == unit.GetLocation(),
          "nearby camp uses city name, unit location and personal era");
    f.yields.plots[owned->index].district = nullptr;
    h.OnImprovementDestroyedByUnit(0, &unit);
    check(f.list.back().type == 0xcc33031a && f.list.back().city_name.empty(),
          "valid ID six tiles away with missing city");
    f.yields.plots[farther->index].district = nullptr;
    f.set_city({13, 6}, 0, 42);
    h.OnImprovementDestroyedByUnit(0, &unit);
    check(f.list.back().type == 0xe1a9060b && f.list.back().GetExtraData(player_era) == 2,
          "seven tiles too far");
    f.game.map = nullptr;
    h.OnImprovementDestroyedByUnit(0, &unit);
    remove();
    f.signals.improvement_destroyed_by_unit.Emit(0, &unit);
    check(f.list.size() == 4 && f.list.back().type == 0xe1a9060b, "no map still awards remote camp");
    f.game.map = &f.map;

    visibility::Manager sight{f.game};
    harvest::World harvest{f.builder, sight};
    relics::Rules rules;
    relics::Culture culture{f.gameplay, rules};
    archaeology::World archaeology{harvest, culture, 7};
    archaeology.live_history = &h;
    const archaeology::Site sites[]{{f.p->index, 100, 0}};
    archaeology.TrackPlayerUsage(sites, 1);
    check(archaeology.GetPlayerCount(0) == 1, "archaeology sees recorded camp");
    f.verify_rng();
}

void levies() {
    Fixture f;
    auto& h = f.history;
    f.define({0x607c613f, 0x34484989});
    auto& capital = f.cities.players[4].cities.try_emplace(
        8, WorkerCityID{4, 8}, f.grants.State(4).religion).first->second;
    capital.identity.location = {5, 6};
    capital.name = "South";
    f.yields.players.slots[4] = {4, &f.viewer};
    f.set_city(capital.GetLocation(), 4, 8);
    capital.identity.capital = true;
    h.OnPlayerLevyMilitary(-1, 4);
    h.OnPlayerLevyMilitary(0, -1);
    h.OnPlayerLevyMilitary(0, 1);
    f.game.map = nullptr;
    h.OnPlayerLevyMilitary(0, 4);
    f.game.map = &f.map;
    f.game.game_attached = false;
    h.OnPlayerLevyMilitary(0, 4);
    f.game.game_attached = true;
    check(f.list.empty(), "levy needs game, IDs, capital and map");
    auto remove = h.SubscribePlayerLevyMilitary();
    f.signals.player_levy_military.Emit(0, 4);
    check(f.list.size() == 1 && f.list[0].type == 0x607c613f && f.list[0].actor == 0 &&
          f.list[0].location == capital.GetLocation() && f.list[0].city_name == "South" &&
          f.list[0].extra == decltype(Moment::extra){{city_state, 4}}, "ordinary levy with capital name");
    const auto* near = f.set_city({6, 6}, 1, 31);
    const auto* far = f.set_city({11, 6}, 2, 32);
    const auto* minor = f.set_city({7, 6}, 4, 33);
    f.set_city({12, 6}, 3, 34);
    Id enemy = -1;
    h.VisitLevyNeighbor(near, 0, enemy);
    for (Id id : {1, 2, 3, 4}) f.relations.war_types.at(f.relations.index(0, id)) = 0;
    h.VisitLevyNeighbor(minor, 0, enemy);
    h.VisitLevyNeighbor(nullptr, 0, enemy);
    check(enemy == -1, "neutral and minor excluded");
    h.VisitLevyNeighbor(near, 0, enemy);
    check(enemy == 1, "first enemy");
    h.VisitLevyNeighbor(far, 0, enemy);
    check(enemy == 2, "later enemy overwrites first");
    h.OnPlayerLevyMilitary(0, 4);
    check(f.list.back().type == 0x34484989 && f.list.back().extra ==
          decltype(Moment::extra){{city_state, 4}, {other_player, 2}}, "last major through radius six");
    f.processor.players[2].alive = false;
    h.OnPlayerLevyMilitary(0, 4);
    remove();
    f.signals.player_levy_military.Emit(0, 4);
    check(f.list.size() == 3 && f.list.back().GetExtraData(other_player) == 1,
          "dead opponent ignored and levy signal removed");
    f.verify_rng();
}

void buildings() {
    Fixture f;
    auto& h = f.history;
    f.define({0xd26a4edd, 0xd455d571, 0x79fff832, 0x9376f9e6, 0x64f5cebf, 0xe749e024, 0xb7bfa65c});
    std::array<BuildingDefinition, 6> rows{};
    rows[0].rules.type_hash = init::MakeHash("BUILDING_AIRPORT");
    rows[1].rules.type_hash = init::MakeHash("BUILDING_MILITARY_ACADEMY");
    rows[2].rules.type_hash = init::MakeHash("BUILDING_STADIUM");
    rows[3].rules.type_hash = init::MakeHash("BUILDING_AQUATICS_CENTER");
    f.signals.buildings = rows;
    f.defs.districts = {{plot_yield::city_center}, {init::MakeHash("DISTRICT_ENCAMPMENT")},
        {init::MakeHash("DISTRICT_AERODROME")}, {init::MakeHash("DISTRICT_WATER_ENTERTAINMENT_COMPLEX")},
        {init::MakeHash("DISTRICT_ENTERTAINMENT_COMPLEX")}, {34567}};
    f.defs.districts[2].replaced_by = {5};
    plot_yield::DistrictState airport{5}, academy{1, true}, stadium{4, true}, aquatics{3, true};
    f.city.plot_state.districts = {&airport, &academy, &stadium, &aquatics};
    f.set_city(f.city.GetLocation(), 0, 42);
    const auto same = h.same_or_replacement;
    const Id replacements[]{0, 1, 2, 3};
    rows[4].replaces = replacements;
    std::vector<Id> seen;
    h.same_or_replacement = [&](auto defs, Id built, Id requested) {
        check(defs.data() == rows.data(), "live building definitions");
        seen.push_back(requested);
        return same(defs, built, requested);
    };
    BuildingConstructedMomentDispatcher d{{h}};
    f.game.game_attached = false;
    check(d.Initialize() && f.signals.building_constructed.Empty(), "no subscription when detached");
    f.game.game_attached = true;
    check(d.Initialize() && d.pairs[0].district == 2 && d.pairs[1].building == 1 &&
          d.pairs[2].district == 4 && d.pairs[3].building == 3, "cached stock pairs");
    auto build = [&](Id type) { d.OnBuildingConstructed(&f.city, type, f.p->index, true); };
    d.OnBuildingConstructed(nullptr, 0, 1, true);
    d.OnBuildingConstructed(&f.city, 0, 1, false);
    f.game.map = nullptr;
    build(1);
    f.game.map = &f.map;
    build(6);
    check(f.list.empty() && seen.empty(), "invalid event stops before checking districts");
    build(0);
    check(f.list.empty() && seen == std::vector<Id>{1, 2, 3}, "incomplete replacement ignored");
    seen.clear();
    airport.complete = true;
    const Id trait[]{8};
    h.traits[0].civilization = trait;
    h.traits[0].leader = std::span<const Id>{};
    rows[4].trait = 8;
    rows[4].rules.wonder = true;
    rows[4].tech_era = 1;
    rows[4].civic_era = 2;
    f.signals.building_constructed.Emit(&f.city, 4, f.p->index, true);
    check(f.list.size() == 3 && f.list[0].type == 0xd26a4edd &&
          f.list[0].location == f.city.GetLocation() && f.list[0].city_name == "North" &&
          f.list[1].type == 0x79fff832 && f.list[1].location == f.p->location &&
          f.list[1].city_name.empty() && f.list[2].type == 0x9376f9e6 &&
          f.list[2].city_name == "North" && f.list[2].location == f.p->location &&
          seen == std::vector<Id>{0}, "wonder, trait, first matching district in order");
    for (const auto& m : f.list)
        check(m.GetExtraData(building_type) == 4 && m.actor == 0, "building ID and actor");
    rows[4].civic_era = -1;
    build(4);
    check(f.list.size() == 4 && f.list.back().type == 0xd455d571 && seen == std::vector<Id>{0, 0},
          "old wonder repeats, duplicate trait and first district suppress further checks");
    rows[4].tech_era = -1;
    build(4);
    check(f.list.back().type == 0xd455d571, "missing prerequisite era");
    rows[4].civic_era = 0;
    build(4);
    check(f.list.back().type == 0xd26a4edd, "same era");
    rows[4].civic_era = 3;
    build(4);
    check(f.list.back().type == 0xd455d571, "tie favors current world era index");
    rows[5].trait = 8;
    h.traits[0].civilization.reset();
    h.traits[0].leader = trait;
    build(5);
    check(f.list.size() == 7, "both definitions required");
    h.traits[0].civilization = std::span<const Id>{};
    d.OnBuildingConstructed(&f.city, 5, -1, true);
    check(f.list.size() == 8 && f.list.back().type == 0x79fff832 && !f.list.back().location.IsValid(),
          "leader trait, new building, missing plot");
    build(1);
    build(2);
    build(3);
    check(f.list.size() == 11 && f.list[8].type == 0x64f5cebf && f.list[9].type == 0xe749e024 &&
          f.list[10].type == 0xb7bfa65c && f.scores.GetPlayerCurrentScore(0) == 11,
          "all four district awards reach score slot zero");
    f.verify_rng();
}

} // namespace

int main() {
    try {
        moments();
        recording();
        rejection();
        contacts();
        camps();
        levies();
        buildings();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
