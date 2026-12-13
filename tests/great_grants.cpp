#include "c6/great_grants.hpp"
#include "c6/great_effects.hpp"
#include "c6/found_city.hpp"
#include "c6/player_events.hpp"
#include "c6/research_effects.hpp"
#include "c6/upkeep.hpp"

#include "c6/eras.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::great_people;
namespace init = c6::initialization;
using Unit = init::StartingUnit;
constexpr PlotCoord start{2, 3}, capital{5, 2}, east{6, 2}, west{4, 2};
constexpr Int gold = 4, faith = 3; // Deliberately use different collection order.

void check(bool condition, const char* reason) {
    if (!condition) throw std::runtime_error(reason);
}

struct Fixture : init::Effects, religion::FaithEffects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{12, 10, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion religion;
    init::StartingGrants units{game, techs, culture, policies, religion, *this, *this};
    GreatPeople people{.classes = {{.unit = 0, .district = 1}, {.unit = 1, .district = 0}},
                       .individuals = {{0, 1, 3}, {0, 1, 1}, {1, 1, 2, true}},
                       .eras = {{1, 50}, {0, 40}, {2, 60}}};
    score::Eras scores;
    eras::GameEras eras{game, people, techs, culture, scores};
    plot_yield::Definitions defs{{0, 1, gold, 2, 5, faith}};
    ZoningDefinition zoning[3]{};
    GreatGrants grants{units, eras, defs, zoning};
    great_people::Player owner{.id = 0, .alive = true, .can_earn_great_people = true};
    GreatPeoplePoints points{people, &owner};
    std::string trace;

    Fixture() {
        gameplay.Initialize(3);
        units.types = {{.hash = 0x3000, .base_moves = 3}, {.hash = 0x4000, .domain = 0, .base_moves = 4}};
        units.plot = [](const Unit&, const Map::Plot&) {
            return init::PlacementPlot{.city_domain_valid = true};
        };
        config.slots[0].level = init::major;
        units.State(0);
        game.players[0].location = start;
        game.players[0].era = 1;
        defs.districts = {{0x3001}, {0x3002}, {0x3003}};
        zoning[0].military_domain = "DOMAIN_SEA";
        zoning[1].military_domain = "DOMAIN_LAND";
        zoning[2].internal = true;
        people.start_era = people.current_era = 1;
        people.turn = 17;
        people.grants = &grants;
        people.gameplay = &gameplay;
        people.alive = {&points};
        people.present = {{0, none, 0, 1, 13}, {1, none, 2, 1, 25}};
    }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, std::uint32_t) override {}
    void Send(movement::Event) override {}
    bool CanTrain(std::uint32_t, Int) override { return false; }
    bool CanConstruct(std::uint32_t, Int) override { return false; }
    Int PurchaseCost(std::uint32_t, religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, religion::FaithItem, Int) override {}
    void Notify(Int, religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override { trace += 'F'; }
    void Report(Int, religion::FaithReport) override { trace += 'R'; }
};

void spawn() {
    Fixture f;
    auto& game = f.people;
    auto& player = f.game.players[0];
    auto& sites = f.grants.locations[0];
    check(game.GetBestSpawnLocation(0, 0) == start && !game.GetBestSpawnLocation(1, 0).IsValid(),
          "only land may use starting coordinates");
    player.capital = capital;
    check(game.GetBestSpawnLocation(0, 0) == capital && !game.GetBestSpawnLocation(none, 0).IsValid(),
          "capital fallback and invalid class");
    game.classes[0].district = none;
    check(!game.CanEverEarnClass(f.points, 0, true), "district reference required even with capital");
    game.classes[0].district = 1;
    f.units.types[0].domain = 1;
    check(!game.GetBestSpawnLocation(0, 0).IsValid(), "air has no spawn rule");
    f.units.types[0].domain = 2;
    City a{7, 0}, b{7, 0};
    plot_yield::DistrictState first{1, true, true}, second{1, true};
    plot_yield::CityState left{{0, 4}, f.map.GetPlotIndex(west), nullptr, {&first}};
    plot_yield::CityState right{{0, 3}, f.map.GetPlotIndex(east), nullptr, {&second}};
    sites.cities.push_back({a, left});
    sites.cities.push_back({b, right});
    check(game.GetBestSpawnLocation(0, 0) == west, "first population tie, pillage ignored");
    b.ChangePopulation(1);
    check(game.GetBestSpawnLocation(0, 0) == east, "current population read");
    second.type = 2;
    f.defs.districts[1].replaced_by = {2};
    first.complete = false;
    check(game.GetBestSpawnLocation(0, 0) == capital, "no replacements or incomplete districts on land");

    DistrictWork one{first, left.center}, two{second, right.center};
    movement::Plot p{}, q{};
    p.location = west;
    q.location = east;
    p.city_domains = q.city_domains = 1;
    sites.districts.push_back({one, &a, &p});
    sites.districts.push_back({two, &b, &q});
    check(game.GetBestSpawnLocation(1, 0) == west, "skip internal sea district");
    second.type = 1;
    a.ChangePopulation(2);
    check(game.GetBestSpawnLocation(1, 0) == east, "last fallback regardless of population");
    first.type = second.type = 0;
    check(game.GetBestSpawnLocation(1, 0) == west, "military sea district by population, unfinished allowed");
    b.ChangePopulation(1);
    check(game.GetBestSpawnLocation(1, 0) == west, "first preferred sea tie");
    p.city_domains = 2;
    check(game.GetBestSpawnLocation(1, 0) == east, "sea mask required");
    sites.districts[1].city = nullptr;
    check(!game.CanEverEarnIndividual(f.points, 2), "sea spawn needs city, no capital fallback");
    sites.districts[1].city = &b;
    check(game.AwardFreePersonByClass(0, 1) && f.units.State(0).units.begin()->second.operations.location == east,
          "sea spawn reaches actual placement");
}

void component() {
    Fixture f;
    auto& grants = f.grants;
    auto& people = f.people;
    Unit unit{0, 0, 11};
    const auto view = unit.GetGreatPerson();
    unit.great_person_individual = unit.great_person_class = unit.great_person_charges = 1;
    unit.InitializeGreatPerson();
    check(view.individual == -1 && view.person_class == -1 && !view.charges, "parent-bound initialization");
    unit.great_person_class = 4;
    unit.great_person_charges = 3;
    unit.ResetGreatPerson();
    check(view.individual == -1 && view.person_class == -1 && !view.charges, "reset updates live component");
    unit.great_person_individual = 0;
    check(!view.IsGreatPerson() && !unit.IsGreatPerson(), "class missing");
    unit.great_person_class = 0;
    unit.great_person_individual = -1;
    check(!view.IsGreatPerson() && !unit.IsGreatPerson(), "individual missing");
    unit.great_person_class = -1;
    check(!unit.IsGreatPerson() && !grants.HasUsedActionCharges(unit) &&
          grants.GetGreatPersonEra(unit) == none && grants.GetGreatPersonEraChronologyIndex(unit) == none,
          "unassigned component");
    grants.report_unit = [&](const Unit& u) {
        check(u.IsGreatPerson() && u.great_person_class == 0 && u.great_person_individual == 0,
              "component written before report");
        f.trace += char('0' + u.GetGreatPersonActionCharges());
    };
    unit.action_charges = 7;
    grants.Set(unit, 0, 0, 3);
    check(view.IsGreatPerson() && view.individual == 0 && view.person_class == 0 &&
          view.charges == 3 && unit.IsGreatPerson(), "live component after assignment");
    grants.ChangeActionCharges(unit, -4);
    grants.ChangeActionCharges(unit, 0);
    check(f.trace == "33" && !grants.HasUsedActionCharges(unit), "negative result rejected, zero delta reports");
    grants.ChangeActionCharges(unit, -1);
    check(f.trace == "332" && unit.GetActionCharges() == 7 && grants.HasUsedActionCharges(unit), "charge use compares against individual");
    check(!people.HasPassiveEffect(0) && !people.HasPassiveEffect(5), "missing birth modifiers");
    people.individuals[0].birth_modifiers = true;
    check(people.HasPassiveEffect(0) && grants.HasPassiveEffect(unit), "resolved birth modifiers");
    people.has_game_effects = false;
    check(!grants.HasPassiveEffect(unit), "missing game effects");
    f.game.players[0].era = 2;
    check(grants.GetGreatPersonEra(unit) == 1 && grants.GetGreatPersonEraChronologyIndex(unit) == 0,
          "collection index differs from chronology");
    f.units.types[0].class_all_eras = true;
    check(grants.GetGreatPersonEra(unit) == 2 && grants.GetGreatPersonEraChronologyIndex(unit) == 2,
          "all eras tag uses owner era");
    people.individuals[0].era = none;
    check(grants.GetGreatPersonEra(unit) == 2 && grants.GetGreatPersonEraChronologyIndex(unit) == none,
          "chronology still requires individual era");
}

void lifecycle() {
    Fixture f;
    auto& p = f.points;
    plot_yield::Player plots;
    great_people::Player other{.id = 9, .alive = true, .can_earn_great_people = true, .plot_player = &plots};
    plots.resource_modifiers.push_back({0, 1, 1, 1});
    p.Initialize(other);
    check(&p.EditPlayer() == &other && p.archive_id == 0x1c0009 && plots.resource_modifiers.empty(),
          "component identity and shared resource rows");
    p.ChangeFreeGreatPersonPoints(1);
    p.ChangePointsRefundPercent(10);
    p.SetNoPatronageWith(gold, true);
    p.SetNoPatronageWith(faith, true);
    p.ChangePatronageDiscountPercent(gold, 5);
    p.ChangeYieldModifierPerEarnedGreatPerson(0, 77);
    p.SetGreatPersonClassNoPoints(0, true);
    p.AddGreatPersonEarnedBoost(1, true, false);
    p.ChangeBonusPointsPerTurn(1, 512);
    p.ChangeBonusPointsPerTurnPercent(1, 50);
    p.DoTurn();
    plots.resource_modifiers.push_back({1, 0, 2, 3});
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.GetPlayer() == &other && p.GetFreeGreatPersonPoints() == 1 &&
          p.GetPointsRefundPercent() == 10 && !p.GetPointsTotal(1) && !p.GetPatronageDiscountPercent(gold) &&
          !p.GetYieldModifierPerEarnedGreatPerson(0) && p.IsNoPatronageWith(gold) && p.IsNoPatronageWith(faith) &&
          p.IsGreatPersonClassNoPoints(0) && p.earned_boosts.size() == 1 && plots.resource_modifiers.empty(),
          "teardown leaves scalar flags, exclusions and boosts");
    f.people.classes.resize(3);
    f.people.yield_count = 7;
    p.Reset();
    check(!p.GetPointsEarnedThisTurn(2) && !p.GetBonusPointsPerTurn(1) && !p.GetBonusPointsPerTurnPercent(1) &&
          !p.GetFreeGreatPersonPoints() && !p.GetPointsRefundPercent() && !p.IsNoPatronageWith(gold) &&
          !p.IsNoPatronageWith(faith) && !p.IsGreatPersonClassNoPoints(0) && p.earned_boosts.empty() &&
          p.archive_id == UINT32_MAX, "reset uses current class count and retains ID");
    p.SetYieldModifierPerEarnedGreatPerson(6, 257);
    check(p.GetYieldModifierPerEarnedGreatPerson(6) == 257, "resized yield table");
}

void city_grant() {
    Fixture f;
    found_city::Record city{{0, 4}, f.units.State(0).religion};
    GrantFreeGreatPersonClassInCity effect;
    check(effect.Initialize(0, -1) && effect.Apply(f.people, city) && f.people.past.timeline.empty(),
          "nonpositive count");
    f.game.players[1].location = west;
    f.grants.granted = [&](Unit&, Int, Int, Int) { city.key.owner = 1; };
    check(effect.Initialize(0, 3 * 256 + 3) && effect.Apply(f.people, city) && !effect.SupportsRemove() &&
          !effect.Remove() && f.people.past.timeline.size() == 2 && f.people.past.timeline[0].player == 0 &&
          f.people.past.timeline[1].player == 1 && f.gameplay.calls == 1,
          "reread city owner per award and ignore exhausted class");
    auto& unit = f.units.State(0).units.begin()->second;
    AdjustUnitGreatPersonCharges charges;
    check(charges.Initialize(511) && charges.Apply(f.grants, unit) && unit.GetGreatPersonActionCharges() == 4 &&
          charges.Remove(f.grants, unit) && unit.GetGreatPersonActionCharges() == 3 &&
          charges.Initialize(4 * 256) && charges.Remove(f.grants, unit) && unit.GetGreatPersonActionCharges() == 3,
          "charge counter ignores underflow while the effect succeeds");
}

void earned_boosts() {
    Fixture f;
    f.techs.definitions = {{25, 0}, {50, 1}};
    f.techs.eras = {{0, {0}}, {1, {1}}};
    f.techs.nodes = {{0}, {1}};
    f.techs.iteration = {1, 0};
    f.techs.boosts = {{0, 40}, {1, 40}};
    f.culture.definitions = {{40, 0}};
    f.culture.eras = {{0, {0}}};
    f.culture.nodes = {{0}};
    f.culture.iteration = {0};
    f.culture.boosts = {{0, 40}};
    auto& first = f.units.State(0);
    first.techs = research::PlayerTechs{f.techs};
    first.culture = civics::PlayerCulture{f.culture};
    auto& second = f.units.State(1);
    PlayerResources stock{Economic{100}, {}};
    influence::PlayerInfluence influence;
    PlayerUpkeep local{f.techs, first.techs, first.treasury, f.culture, first.culture, influence, stock};
    PlayerUpkeep foreign{f.techs, second.techs, second.treasury, f.culture, second.culture, influence, stock};
    great_people::Player observer{.id = 1};
    GreatPeoplePoints others{f.people, &observer};
    local.great_people.emplace(f.points, f.defs.types);
    foreign.great_people.emplace(others, f.defs.types);
    init::EventManager a, b;
    f.game.players[0].upkeep = &local;
    f.game.players[1].upkeep = &foreign;
    a.Initialize(&f.game.players[0]);
    b.Initialize(&f.game.players[1]);
    a.InitializeListeners(&f.game);
    b.InitializeListeners(&f.game);

    research_effects::GrantBoostWithGreatPerson tech, civic, outsider;
    check(tech.Initialize(0, true, false) && tech.Apply(f.points) && tech.Apply(f.points) &&
          civic.Initialize(1, false, false) && civic.Apply(f.points) &&
          outsider.Initialize(0, false, true) && outsider.Apply(f.points) && outsider.Apply(others),
          "install class and recipient filters");
    const auto snapshot = f.points.GetGreatPersonEarnedBoosts(0);
    check(snapshot == std::vector<GreatPersonEarnedBoost>{{0, true, false}, {0, true, false}, {0, false, true}} &&
          f.points.GetGreatPersonEarnedBoosts(none).empty(), "selection preserves order and duplicates");
    Unit wrong{1, 0, 19};
    wrong.great_person_class = 1;
    f.points.OnGreatPersonCreated(wrong, 0, 3, 100, local, f.gameplay);
    check(!f.gameplay.calls, "class comes from the unit and foreign acquisition skips domestic boost");

    local.research_effects.boost = [&](research::BoostReport event, Int id, Int, Int source) {
        if (event != research::BoostReport::triggered) return;
        check(source == 2 && f.people.past.timeline.size() == 1, "research source and advanced timeline");
        f.trace += char('0' + id);
        if (!id) tech.Remove(f.points);
    };
    civics::CivicEffects events;
    second.culture.effects = &events;
    events.boost = [&](civics::BoostReport event, Int id, Int, Int source) {
        if (event != civics::BoostReport::triggered) return;
        check(!id && source == 2, "foreign civic source");
        f.trace += 'C';
    };
    f.grants.granted = [&](Unit&, Int, Int, Int) { f.trace += 'G'; };
    check(f.people.AwardFreePersonByClass(0, 0) && f.trace == "01CG" &&
          first.techs.boost_triggered == std::vector<bool>{true, true} &&
          !first.culture.boost_triggered[0] && second.culture.boost_triggered[0] &&
          f.gameplay.calls == 4 && f.gameplay.seed == 0xa078995f,
          "one replacement draw then two separate technology pools and a foreign civic");
    check(f.points.GetGreatPersonEarnedBoosts(0).size() == 1 && snapshot.size() == 3,
          "removal during dispatch does not invalidate current selection");
    const auto& unit = first.units.begin()->second;
    others.OnGreatPersonCreated(unit, 999, 3, 5, foreign, f.gameplay);
    check(f.gameplay.calls == 4, "exhausted matching pool consumes no further draw");
    check(civic.Initialize(0, false, false) && civic.Apply(f.points), "install domestic inspiration");
    f.points.OnGreatPersonCreated(unit, none, 4, 15, local, f.gameplay);
    check(first.culture.boost_triggered[0] && f.gameplay.calls == 5 && f.gameplay.seed == 0xd08e6fac,
          "domestic inspiration ignores the supplied individual, currency and percentage");
}

void recruitment() {
    Fixture f;
    auto& people = f.people;
    auto& player = f.units.State(0);
    f.points.SetPointsTotal(0, 13 * 256 + 9);
    check(people.present[0].player == 0, "live spawn admits claim");
    f.units.dispatch = [&](init::GrantStep step, Int, Unit* unit, Int city) {
        if (step == init::GrantStep::game_unit) {
            check(city == -1 && !unit->IsGreatPerson() && people.present[0].turn == 17,
                  "unit allocated after grant stamp, without city");
            f.trace += 'U';
        }
        if (step == init::GrantStep::entry_effects) f.trace += 'E';
    };
    f.grants.report_unit = [&](const Unit& unit) {
        check(!unit.operations.location.IsValid() && unit.GetGreatPersonActionCharges() == 3, "set before placement");
        f.trace += 'S';
    };
    f.grants.created = [&](Unit& unit) {
        check(unit.operations.location == start && people.past.timeline.empty() &&
              player.movement.units.at(unit.id).remaining_q8 == 768, "recruit retains movement");
        f.trace += 'C';
    };
    f.grants.granted = [&](Unit& unit, Int person, Int yield, Int percent) {
        check(unit.IsGreatPerson() && !person && yield == none && !percent &&
              people.GetAvailablePersonByClass(0) == 1 && people.past.timeline.at(0).turn == 17 &&
              f.points.GetPointsTotal(0) == 13 * 256 + 9, "timeline advances before granted signal and debit");
        f.trace += 'G';
    };
    f.grants.manage_person = [&](Int owner, movement::Id id) {
        check(!owner && player.units.contains(id), "AI event includes new unit");
        f.trace += 'A';
    };
    f.grants.report_grant = [&](const Unit& u, Int type, Int person) {
        check(!type && !person && u.great_person_individual == person, "report uses original entry");
        f.trace += 'R';
    };
    people.report_timeline = [&] { f.trace += 'T'; };
    people.report_points = [&](Int) { f.trace += 'P'; };
    people.RecruitPerson(f.points, 0);
    check(f.trace == "USECGARTP" && f.points.GetPointsTotal(0) == 9 && player.units.size() == 1 &&
          f.units.occupants.GetUnits(start, 0).size() == 1 && f.gameplay.calls == 1 &&
          f.gameplay.seed == 0xc5531b80, "recruitment ordering, roster and singleton RNG");
}

void grant() {
    Fixture f;
    auto& game = f.people;
    NewPersonInitializationParameters parameters;
    check(!parameters.finish_moves && !parameters.outside_timeline && parameters.yield == none &&
          parameters.percent == 0, "default grant parameters");
    Entry invalid;
    check(!game.GrantPerson(invalid, 0) && invalid.player == none && !game.AwardFreePersonByClass(0, -1),
          "invalid entry short circuit");
    game.has_game = false;
    check(!game.GrantPerson(game.present[0], 0) && game.present[0].turn == none, "missing game");
    game.has_game = true;
    auto& sea = game.present[1];
    check(!game.GrantPerson(sea, 0) && sea.turn == 17 && sea.player == 0 &&
          f.units.State(0).units.empty() && !f.gameplay.calls, "failed spawn retains player and turn only");
    Entry missing{0, none, 9, 1};
    check(!game.GrantPerson(missing, 0) && missing.turn == 17, "stamp precedes individual lookup");

    f.units.plot = [](const Unit&, const Map::Plot&) { return init::PlacementPlot{.impassable = true}; };
    game.individuals[0].birth_modifiers = true;
    f.grants.manage_person = [&](Int, movement::Id) { f.trace += 'A'; };
    check(game.GrantPerson(game.present[0], 0) && f.trace.empty() &&
          !f.units.State(0).units.begin()->second.operations.location.IsValid() &&
          game.past.timeline.size() == 1, "failed placement still grants, current passive skips AI");
    f.game.players[0].era = 2;
    game.individuals[1].birth_modifiers = true;
    game.present[0].player = 7;
    check(game.AwardFreePersonByClass(0, 0) && f.trace == "A" &&
          game.past.timeline.back().player == 0 && !game.IsClassAvailable(0) && f.gameplay.calls == 1,
          "free award bypasses claim, obsolete passive triggers AI and exhaustion skips RNG");
}

void patronage() {
    for (Int yield : {gold, faith}) {
        Fixture f;
        auto& game = f.people;
        auto& points = f.points;
        auto& player = f.units.State(0);
        auto& balance = f.religion.players[0].faith_q8;
        points.ChangeFreeGreatPersonPoints(2);
        points.SetPointsTotal(0, 3 * 256 + 128);
        points.ChangePointsRefundPercent(25);
        points.ChangePatronageDiscountPercent(gold, 127);
        points.ChangePatronageDiscountPercent(-1, 15);
        check(points.GetPatronageDiscountPercent(-1) == 0 &&
              points.GetPatronageDiscountPercent(gold) == 100 && game.GetPatronizeCost(points, 0, gold) == 1,
              "discount bound and minimum cost");
        points.ChangePatronageDiscountPercent(gold, -120);
        check(game.GetPatronizeCost(points, 0, gold) == 320, "negative discount clamped");
        points.ChangePatronageDiscountPercent(gold, 33);
        check(game.GetPatronizeCost(points, 0, gold) == 215 && game.GetPatronizeCost(points, 0, faith) == 230 &&
              game.GetPatronizeCost(points, 0, 0) == INT32_MAX && game.GetPatronizeCost(points, 2, gold) == INT32_MAX,
              "Q8 discount, floored available points, invalid currency and unavailable person");
        const Int price = yield == gold ? 215 : 230;
        player.treasury.SetGoldBalance(price * 256 - 1);
        balance = price * 256 - 1;
        check(!game.CanPatronizePerson(points, 0, yield), "one Q8 below cost");
        player.treasury.ChangeGoldBalance(1);
        ++balance;
        points.SetNoPatronageWith(yield, true);
        points.SetNoPatronageWith(0, true);
        check(points.IsNoPatronageWith(yield) && !points.IsNoPatronageWith(0) &&
              !points.IsNoPatronageWith(yield == gold ? faith : gold), "independent currency switches");
        game.PatronizePerson(points, 0, yield);
        points.SetNoPatronageWith(yield, false);
        game.present[0].player = 0;
        game.PatronizePerson(points, 0, yield);
        game.present[0].player = none;
        game.PatronizePerson(points, 0, 0);
        check(!f.gameplay.calls && player.units.empty() && player.treasury.GetGoldBalance() == price * 256 &&
              balance == price * 256 && game.CanPatronizePerson(points, 0, yield), "rejections leave purchase intact");
        f.grants.created = [&](Unit& unit) {
            check(!player.movement.units.at(unit.id).remaining_q8, "patronage ends moves before creation signal");
            f.trace += 'C';
        };
        f.grants.granted = [&](Unit&, Int person, Int currency, Int percent) {
            check(person == 0 && currency == yield && percent == 61, "Q8 share of missing points");
            f.trace += 'G';
        };
        game.points_changed = [&](Int, Int, Q8, Q8 delta) {
            check(delta == 64 && balance == price * 256 && player.treasury.GetGoldBalance() == balance,
                  "whole stored points debited, full cost refund before currency");
            f.trace += 'P';
        };
        player.treasury.gold_report = [&](Int) { f.trace += '$'; };
        game.PatronizePerson(points, 0, yield);
        check(f.trace == (yield == gold ? "CGP$" : "CGPFR") && points.GetPointsTotal(0) == 5 * 256 + 192 &&
              player.treasury.GetGoldBalance() == (yield == gold ? 0 : price * 256) &&
              balance == (yield == faith ? 0 : price * 256) && f.gameplay.calls == 1,
              "shared roster, free points, fractional remainder and exact payment");
    }
    Fixture f;
    f.people.present[0].cost = 0;
    f.units.State(0).treasury.SetGoldBalance(200 * 256);
    f.grants.granted = [&](Unit&, Int, Int, Int percent) {
        check(!percent, "zero recruit cost uses default percent");
        f.trace += 'Z';
    };
    f.people.has_game = false;
    f.people.PatronizePerson(f.points, 0, gold);
    check(f.trace.empty() && f.units.State(0).treasury.GetGoldBalance() == 200 * 256 &&
          !f.gameplay.calls && f.units.State(0).units.empty(), "failed grant spends nothing");
    f.people.has_game = true;
    f.people.PatronizePerson(f.points, 0, gold);
    check(f.trace == "Z" && !f.units.State(0).treasury.GetGoldBalance(), "base cost still payable");
}

void world_guarantee() {
    struct Effects : world::Effects {
        void Run(world::Step) override { throw std::runtime_error("unexpected fallback"); }
        std::uint32_t MapComponentCount() const override { return 0; }
        void MapComponentTurn(std::uint32_t) override {}
        void CheckGuarantees(Int, Int) override { throw std::runtime_error("unbound guarantees"); }
        std::span<const Int> AliveMajors() const override { return {}; }
        std::optional<Int> PercentVolcanoesActive(Int) const override { return {}; }
        void ReportVolcano(Int, bool) override {}
        bool IsRevealed(Int, Int) const override { return false; }
        void NotifyVolcano(Int, Int, std::uint32_t) override {}
        void CompilePossibleEvents(Int, world::EventChoices&) override {}
        void LogPossibleEvents(Int) override {}
        void ApplyEvent(const world::PossibleEvent&) override {}
        Int DiplomaticFavorPerTurnQ8(Int, bool) const override { return 0; }
        void ChangeDiplomaticFavor(Int, Int, Int) override {}
        bool HasDiscussions() const override { return false; }
    } effects;
    Fixture f;
    WorldTurnManager turns{f.gameplay, effects};
    f.people.timeline_initialized = true;
    turns.great_people = &f.people;
    f.people.gameplay = nullptr;
    f.people.map_limits = {{0, 1}, {1, 1}};
    f.people.AddGuarantee(0, 0, none);
    turns.GreatPeopleDoTurn();
    turns.GreatPeopleDoTurn();
    const auto& units = f.units.State(0).units;
    check(units.size() == 1 && units.begin()->second.IsGreatPerson() &&
          units.begin()->second.operations.location == start && f.people.guarantees.empty() &&
          f.people.past.timeline.size() == 1 && f.people.gameplay == &f.gameplay && !f.gameplay.calls,
          "world turn awards the last available person once");
    f.people.Reset();
    turns.GreatPeopleDoTurn();
    check(f.people.timeline_initialized && f.people.IsClassAvailable(0) && f.people.IsClassAvailable(1) &&
          f.gameplay.calls == 2 && f.gameplay.seed == 0x1bc3e5b9, "reset restarts first turn rolls");
}

void game_lifecycle() {
    Fixture f;
    auto& people = f.people;
    auto& events = f.game.GetSignals();
    people.timeline_initialized = true;
    people.past.timeline = people.present;
    people.rejections = {{7, 2}};
    people.AddGuarantee(0, 0, 2);
    people.gameplay = nullptr;
    people.initialize_logging = [&] {
        check(people.parent == &f.game && people.gameplay == &f.gameplay && people.guarantees.empty()
              && !events.great_person_points.Empty() && !events.game_era_changed.Empty() &&
              events.player_era_changed.Empty(), "subscribe after reset, before logging");
        f.trace += "L";
    };
    people.Initialize(&f.game, true);
    check(f.trace == "L" && !people.timeline_initialized && people.present.size() == 2 &&
          people.rejections.empty() && people.past.timeline.empty() && !f.gameplay.calls,
          "initialization clears history, claims, rejections and guarantees without rolling");
    for (Int i : {0, 1}) {
        const auto& row = people.present[i];
        check(!row.IsValid() && row.individual == none && row.person_class == i && row.player == none &&
              row.era == none && row.cost == INT32_MAX && row.turn == none, "indexed empty slot");
    }
    f.owner.human = true;
    people.present[0] = {0, none, 0, 1, 2};
    f.points.SetPointsTotal(0, 512);
    check(people.present[0].player == 0, "points producer dispatches claim");
    people.UnsubscribeFromSignals();
    people.present[0].player = none;
    f.points.SetPointsTotal(0, 513);
    check(people.present[0].player == none && events.game_era_changed.Empty() &&
          events.great_person_points.Empty(), "detached producer cannot claim");
    people.SubscribeToSignals(true);
    people.Reset();
    check(!events.game_era_changed.Empty() && !people.present[0].IsValid() &&
          f.points.GetPointsTotal(0) == 513, "reset retains consumers and player balances");
    f.grants.obsolete_religion = true;
    people.classes[1].found_religion = true;
    people.AddGuarantee(0, 1, 2);
    people.AddGuarantee(1, 1, 2);
    people.AddGuarantee(0, 1, none);
    people.OnGameEraChanged(1, none);
    people.OnPlayerEraChanged(none, 1, 2);
    people.OnPlayerEraChanged(0, 1, none);
    check(people.guarantees.size() == 3, "sentinels do not dispatch");
    people.OnPlayerEraChanged(0, 1, 2);
    check(people.guarantees.size() == 2 && people.guarantees[0].player == 1,
          "player filter only considers the advancing player");
    people.OnGameEraChanged(1, 2);
    check(people.guarantees.size() == 1 && people.guarantees[0].era == none,
          "game era considers all players without processing ordinary guarantees");
    people.AddGuarantee(0, 1, 2);
    f.eras.SetCurrentEra(2, 7);
    check(people.guarantees.size() == 1, "world producer uses game era subscription");
    people.SubscribeToSignals(false);
    people.AddGuarantee(0, 1, 2);
    f.game.config.eras = {{100, 0}, {101, 1}, {102, 2}};
    f.game.SetEra(0, 2);
    check(events.game_era_changed.Empty() && !events.player_era_changed.Empty() &&
          people.guarantees.size() == 1 && !f.gameplay.calls, "player era producer without GameEras");
    people.Uninitialize();
    check(people.guarantees.empty() && events.great_person_points.Empty() &&
          events.player_era_changed.Empty(), "shutdown resets and detaches");
    people.initialize_logging = {};
    people.classes.clear();
    people.Initialize(nullptr, true);
    check(!people.has_game && !people.gameplay && people.present.empty() && !people.listeners.points,
          "detached game and empty catalog");
}

void guarantees() {
    Fixture f;
    auto& game = f.people;
    GuaranteeEntry row{1, 3, 4};
    check(row.person_class == 1 && row.player == 3 && row.era == 4, "guarantee field order");
    game.AddGuarantee(none, 0, none);
    game.AddGuarantee(0, none, 2);
    game.AddGuarantee(0, 0, none);
    game.AddGuarantee(0, 1, 1);
    game.CheckGuarantees(1, 3);
    check(game.guarantees.size() == 2 && game.guarantees[0].person_class == 0 && !f.gameplay.calls,
          "invalid rows dropped, era and player filters preserve order");
    game.CheckGuarantees(none, none);
    check(game.guarantees.size() == 2 && game.past.timeline.empty(), "wait for last available person");
    game.map_limits = {{0, 1}, {1, 1}};
    game.CheckGuarantees(none, 0);
    check(game.past.timeline.size() == 1 && !game.IsClassAvailable(0) && game.guarantees.size() == 1 &&
          !f.gameplay.calls, "last person granted at cap");
    game.AddGuarantee(0, 0, none);
    game.CheckGuarantees(none, 0);
    game.CheckGuarantees(1, 0);
    check(game.guarantees.size() == 1 && game.guarantees.front().person_class == 1 &&
          game.present[1].turn == 17, "prior recipient satisfies general guarantee, failed sea award retained");
    game.present[1] = {1};
    f.grants.obsolete_religion = true;
    game.classes[1].found_religion = true;
    game.CheckGuarantees(1, 0);
    check(game.guarantees.empty() && !f.gameplay.calls, "obsolete religion drops founder guarantee");
    game.AddGuarantee(0, 0, 2);
    game.CheckGuarantees(2, 0);
    check(game.guarantees.empty() && game.past.timeline.size() == 2 && !game.IsClassAvailable(0) &&
          game.past.timeline[1].individual == 1 && f.gameplay.calls == 1 && f.gameplay.seed == 0xc5531b80,
          "era guarantee ignores map cap and prior receipt, appends rolled candidate without replacement");

    Fixture nested;
    auto& people = nested.people;
    people.map_limits = {{0, 2}};
    people.AddGuarantee(0, 0, none);
    people.CheckGuarantees(none, none);
    check(people.guarantees.size() == 1, "waiting guarantee queued");
    people.AddGuarantee(1, 0, none);
    nested.game.players[1].location = west;
    check(people.AwardFreePersonByClass(0, 0) && people.guarantees.empty() &&
          people.past.timeline.size() == 2 && people.past.timeline[1].player == 1 &&
          nested.units.State(1).units.size() == 1 && nested.gameplay.calls == 1,
          "grant rechecks guarantees after replacement, recursively awards final candidate");
}

} // namespace

int main() {
    try {
        spawn();
        component();
        lifecycle();
        city_grant();
        earned_boosts();
        recruitment();
        grant();
        patronage();
        guarantees();
        world_guarantee();
        game_lifecycle();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
