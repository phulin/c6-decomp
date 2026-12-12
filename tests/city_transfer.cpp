#include "c6/city_transfer.hpp"
#include "c6/eras.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6;
using namespace c6::city_transfer;
namespace init = c6::initialization;
constexpr Int free_id = 5;
constexpr PlotCoord center{12, 8};
constexpr Hash first = 65536;
using Notice = std::tuple<Int, Hash, Int>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor turns;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    city_transfer::World world{cities, &ages};
    city_transfer::Player source{world, 0};
    plot_yield::Definitions defs;
    plot_yield::Rules plots{map, defs};
    std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{free_id, plots, units};
    FreeCitiesManager free{&npc};
    std::vector<Notice> notices;
    std::vector<Step> steps;
    std::vector<Hash> reports;
    std::vector<Int> updates;

    Fixture() {
        game.lists.majors = {2, 0, 1, 3};
        game.lists.alive = game.lists.ever_alive = {2, 0, 1, free_id, 3};
        game.lists.free = {free_id};
        for (Int id : game.lists.alive) {
            config.slots[id].level = id == free_id ? init::free_cities : init::major;
            turns.players[id].major = id != free_id;
            turns.players[id].alive = true;
        }
        config.slots[6].level = init::barbarian;
        cities.plots.resize(map.GetPlotCount());
        cities.center_district = 0;
        cities.capital_buildings = {false, true};
        cities.workers = [](Record& city) {
            WorkerInputs inputs{city.key};
            inputs.food_surplus_q8 = [] { return 0; };
            return inputs;
        };
        world.free_cities = &free;
        world.effects.signal = [&](Step step, Record&, Int) { steps.push_back(step); };
        world.effects.report = [&](Hash type, const Record&, Int) { reports.push_back(type); };
        world.effects.notify = [&](Int id, Hash type, const Record& city) {
            notices.emplace_back(id, type, city.key.owner);
        };
        world.effects.revealed = [](Int id, PlotCoord) { return id == 2; };
        world.effects.update_blocking = [&](Int id) { updates.push_back(id); };
        world.RefreshViews();
    }

    Record& create(Int owner = 0, PlotCoord where = center, bool capital = false) {
        found_city::Parameters params{owner, capital, capital, init::none, 8, "Harbor"};
        auto* city = cities.Create(owner, params, where, false);
        check(city != nullptr, "fixture placement");
        world.RefreshViews();
        return *city;
    }

    Record& only(Int owner) {
        auto& list = cities.players.at(owner).cities;
        check(list.size() == 1, "single city expected");
        return list.begin()->second;
    }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, religion::FaithItem, Int) override {}
    void Notify(Int, religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(religion::CityReligion&, Int, Int) override {}
    void ReportReligion(const religion::CityReligion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const religion::CityReligion&, const religion::CityReligion&, Int, bool) const override {
        return 0;
    }
};

void occupation() {
    Fixture f;
    auto& world = f.world;
    auto& first_city = f.create();
    auto& second = f.create(0, {20, 8});
    auto& third = f.create(0, {28, 8});
    first_city.city.population = 8;
    second.city.population = third.city.population = 4;
    auto& diplomacy = world.diplomacy[0];
    SetOwnerBeforeOccupation(first_city, 2);
    SetLastTransferType(first_city, cultural);
    check(GetOwnerBeforeOccupation(first_city) == 2 && GetLastTransferType(first_city) == cultural &&
          GetTurnCityFounded(first_city) == 8, "city fields");
    world.SetOccupied(first_city, true);
    world.SetOccupied(first_city, true);
    check(f.reports == std::vector<Hash>{0xde2d2813} && world.IsOccupied(first_city, false),
          "report occupation transitions once");
    world.FindandMovetoNewCapital(0);
    check(second.identity.capital && second.buildings.HasBuilding(1) && !third.identity.capital,
          "first largest eligible city receives the palace");
    f.cities.SetAsCapital(second, false);
    diplomacy.no_penalties = true;
    check(diplomacy.IsNoOccupationPenalties() && !world.IsOccupied(first_city, false) &&
          world.IsOccupied(first_city, true), "raw occupation ignores exemption");
    world.FindandMovetoNewCapital(0);
    check(first_city.identity.capital, "capital query respects exemption");
    world.CheckIfOccupyingCities(0, 2);
    check(diplomacy.IsOccupyingOriginalCity(2) && !diplomacy.IsOccupyingOriginalCity(-1) &&
          !diplomacy.IsOccupyingOriginalCity(64), "raw occupation read and range");
    diplomacy.occupying[6] = diplomacy.occupying[free_id] = true;
    for (Int other : {-1, 6, free_id}) world.CheckIfOccupyingCities(0, other);
    check(diplomacy.occupying[6] && diplomacy.occupying[free_id], "skip NPC targets");
    world.SetOccupied(first_city, false);
    world.CheckIfOccupyingCities(0, 2);
    check(!diplomacy.IsOccupyingOriginalCity(2) && f.reports.size() == 2, "clear stale cache");
}

void loyalty() {
    Fixture f;
    auto& w = f.world;
    auto& city = f.create();
    auto& s = w.state(city);
    for (Int id : {-1, 0, free_id}) s.BeginMartialLaw(f.game, id);
    check(!s.IsMartialLaw(), "no martial law against self or non-major");
    s.BeginMartialLaw(f.game, 1);
    check(s.GetMartialLawTarget() == 1 && s.IsMartialLaw(), "martial law target");
    s.EndMartialLaw();
    check(s.GetMartialLawTarget() == -1, "martial law reset");
    w.rules = {82, 83, 84, 41, 42, 43};
    const std::vector<identity::Presence> old{{1, 1234, true}, {2, 42, false}};
    auto& local = city.identity;
    local.transfer_player = s.activation.transfer_player = 3;
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 42 * 256 && s.IsMartialLaw(), "original owner combat");
    local.original_owner = 1;
    SetOwnerBeforeOccupation(city, 0);
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 43 * 256, "pre-occupation owner combat");
    SetOwnerBeforeOccupation(city, 2);
    f.turns.players[1].alive = false;
    w.DoCityTransferred(city, old, 1, city_transfer::combat, 799);
    check(local.loyalty_q8 == 41 * 256 && !s.IsMartialLaw(), "defeated previous owner");
    w.DoCityTransferred(city, old, 1, rejected, 799);
    check(local.loyalty_q8 == 799 && local.accumulated.empty(), "preserve fractional loyalty");
    w.DoCityTransferred(city, old, 1, liberation, 799);
    check(local.loyalty_q8 == 84 * 256, "liberation");
    w.DoCityTransferred(city, old, 1, init::none, 799);
    check(local.loyalty_q8 == 82 * 256, "other transfers use starting loyalty");
    std::vector<Int> expelled;
    w.effects.signal = [&](Step step, Record&, Int other) {
        if (step == Step::expel) expelled.push_back(other);
    };
    w.effects.placement = [&](WorkerCityID key, Int reason) {
        check(key == city.key && reason == 6 && expelled.empty(), "placement before expulsion");
    };
    w.DoCityTransferred(city, old, 1, cultural, 799);
    check(local.loyalty_q8 == 83 * 256 && local.accumulated[0].rejected &&
          local.accumulated[1].amount_q8 == 42 && local.transfer_player == -1 &&
          s.activation.transfer_player == -1 && expelled == std::vector<Int>{2, 1, 3},
          "cultural history, target clearing and major order");
    auto& free = f.create(free_id, {22, 12});
    w.DoCityTransferred(free, old, 0, rejected, 799);
    check(free.identity.loyalty_q8 == 82 * 256 && free.identity.HasBeenRejectedByPlayer(1),
          "rejecting to free cities restores accumulated influence");
}

void transfer() {
    Fixture f;
    auto& w = f.world;
    auto& old = f.create(0, center, true);
    auto& next = f.create(0, {21, 8});
    f.create(1, {31, 11}, true);
    const WorkerCityID key = old.key;
    old.city.population = 5;
    old.city.growth.food_q8 = 321;
    old.buildings.entries[0] = {static_cast<std::int16_t>(f.map.GetPlotIndex(center)), 3, true};
    old.identity.accumulated = {{1, 111, true}};
    old.identity.transfer_player = 1;
    w.state(old).garrison_damage = 23;
    w.state(old).outer_damage = 55;
    std::vector<Int> purchased{9999};
    check(w.GetPurchasedPlots(key, purchased) == 8 &&
          std::ranges::is_sorted(purchased, std::greater<>{}), "reverse plot order appends");
    const std::array<Int, 5> extra{-1, 59, 60, 59, 9999};
    w.SetPurchasedPlots({0, 42}, extra);
    check(f.steps.empty(), "missing city ignored");
    w.SetPurchasedPlots(key, extra);
    check(f.steps == std::vector{Step::plot_yields, Step::valid_domains,
                                 Step::plot_yields, Step::valid_domains}, "only changed valid plots");
    auto& a = f.cities.plots[59];
    auto& b = f.cities.plots[60];
    a.improvement = 7;
    b.improvement = 8;
    a.improvement_owner = b.improvement_owner = 0;
    w.effects.can_build = [](Int type, Int owner) { return type == 7 && owner == 1; };
    w.diplomacy[0].occupying[1] = true;
    auto* created = w.Transfer(old, 1, cultural);
    check(created && created->key.owner == 1 && created->key.id == 131073 &&
          !w.FindCity(0, key.id) && !w.diplomacy[0].occupying[1], "remove before creating fresh ID");
    check(next.identity.capital && !created->identity.capital && created->original_capital &&
          created->identity.original_owner == 0 && GetOwnerBeforeOccupation(*created) == 1 &&
          created->name == "Harbor" && created->founded == 8, "city provenance and capital replacement");
    check(created->city.population == 5 && created->city.growth.food_q8 == 0 &&
          created->buildings.IsPillaged(0) && !created->buildings.HasBuilding(1) &&
          created->buildings.GetEraCreated(0) == 3 && w.state(*created).garrison_damage == 23 &&
          w.state(*created).outer_damage == 55, "restore selected center and building state");
    check(created->faith.parent == &created->view && created->view.owner.id == 1 &&
          created->faith.GetNumFollowers(-1) == 5, "religion rebound to recipient");
    check(a.working == created->key && a.purchased == created->key && a.owner == 1 &&
          a.improvement_owner == 1 && a.improvement == 7 && b.improvement == -1,
          "restore distant purchases and only permitted improvements");
    check(f.reports == std::vector<Hash>{0xcf61eb26, 0xe05ec908} && f.gameplay.calls == 0,
          "cultural report order and RNG");
    check(f.game.players[0].city_order == std::vector<Int>{131073} &&
          f.game.players[1].city_order == std::vector<Int>{65536, 131073} &&
          w.pressure.at(center) == &created->identity && f.religions.alive_cities.size() == 3 &&
          w.pressure.player(0).capital == &next.identity, "live manager views");
    bool refused = false;
    try { w.Transfer(*created, 0, liberation); }
    catch (const std::invalid_argument&) { refused = true; }
    check(refused && w.Find(created->key) == created, "unsupported path fails before removal");
    w.Destroy(nullptr);
    w.Destroy(created);
    check(!w.Find({1, 131073}) && !w.pressure.at(center) && !a.purchased &&
          f.religions.ever_alive_cities.size() == 2, "transfer teardown");
}

void pressure_and_failure() {
    Fixture f;
    auto& old = f.create();
    auto& recipient = f.create(1, {25, 10});
    recipient.faith.majority = 2;
    const auto adjacent = f.map.GetAdjacentPlotLocation(center, 1);
    f.grants.occupants.AddUnit({0, 77}, adjacent, 3, f.map);
    f.grants.occupants.AddUnit({2, 78}, adjacent, 4, f.map);
    f.grants.occupants.AddUnit({1, 79}, adjacent, 4, f.map);
    std::vector<Hash> visited;
    f.world.effects.dominant = [&](init::Occupant unit) {
        visited.push_back(unit.id);
        return unit.id == 78;
    };
    const Int expected = 2 * old.faith.PressureNeededForMajority(2);
    auto* next = f.world.Transfer(old, 1, cultural);
    const auto& rows = next->faith.entries;
    check(visited == std::vector<Hash>{77, 78} && rows.back().type == 2 &&
          rows.back().pressure == expected, "first adjacent dominant unit doubles required pressure");
    f.cities.plots.at(f.map.GetPlotIndex(center)).impassable = true;
    f.world.effects.dominant = {};
    const auto key = next->key;
    check(!f.world.Transfer(*next, 0, cultural) && !f.world.Find(key) &&
          !f.world.pressure.at(center) && f.game.players[0].city_order.empty(),
          "failed creation leaves old city destroyed");
}

void commands() {
    Fixture f;
    auto& city = f.create();
    Destroy handler{f.world};
    Destroy::Request request;
    auto& activation = f.world.state(city).activation;
    handler.handler.reset();
    check(!handler.MakeRequest(4, request) && !request.directive, "missing command");
    handler.handler = 7;
    check(handler.MakeRequest(4, request) && request.type == 7 && request.directive == 4,
          "decode destroy request");
    check(handler.CanStart(nullptr, request) && !handler.CanStart(&activation, request),
          "reject requires rebellion");
    auto& dip = f.world.diplomacy[0];
    diplomacy::PlayerDiplomacy relations;
    dip.relations = &relations;
    check(dip.DisposeOfRebelledCity(activation) == 0, "no previous player");
    activation.SetJustRebelledFrom(1);
    activation.SetJustConqueredFrom(3);
    check(dip.DisposeOfRebelledCity(activation) == 0, "not allied");
    relations.allied[1] = true;
    check(dip.DisposeOfRebelledCity(activation) == 4, "ordinary alliance");
    dip.permanent[1] = true;
    check(dip.DisposeOfRebelledCity(activation) == 0, "permanent alliance");
    f.game.lists.free = {-1, free_id};
    check(!handler.CanStart(&activation, request), "only first free ID considered");
    f.game.lists.free.clear();
    check(!handler.CanStart(&activation, request), "no free ID");
    f.game.lists.free = {free_id};
    check(handler.CanStart(&activation, request) && Destroy::UpdatesEndTurnBlockingState(),
          "rejection eligible and updates blockers");
    handler.MakeRequest(2, request);
    city.identity.accumulated = {{1, 2, true}};
    SetLastTransferType(city, cultural);
    handler.Start(city, {});
    check(activation.GetJustRebelledFrom() == 1, "missing parameters");
    handler.Start(city, request);
    check(activation.GetJustRebelledFrom() == -1 && activation.GetJustConqueredFrom() == -1 &&
          city.identity.accumulated.empty() && f.steps.back() == Step::kept, "keep decision");
    handler.MakeRequest(4, request);
    activation.SetJustRebelledFrom(1);
    handler.Start(city, request);
    auto& result = f.only(free_id);
    check(GetLastTransferType(result) == rejected && result.identity.HasBeenRejectedByPlayer(0),
          "second transfer marks rejecting player");
}

void rebellion() {
    Fixture f;
    auto& city = f.create();
    f.source.TransferCityByCulturalIdentity(42, 1);
    f.source.TransferCityByCulturalIdentity(first, -1);
    city.identity.owner = -1;
    f.source.TransferCityByCulturalIdentity(first, 1);
    check(f.steps.empty() && f.notices.empty(), "absent city, target and owner");
    city.identity.owner = 0;
    city.identity.transfer_player = free_id;
    city.identity.accumulated = {{1, 129, false}};
    city.identity.occupied = true;
    SetOwnerBeforeOccupation(city, 3);
    f.world.diplomacy[0].occupying[3] = true;
    f.world.effects.free_city = [&](const Record& old) {
        check(&old == &city && f.game.players[0].city_order.size() == 1, "pre-transfer NPC snapshot");
        return FreeCityTransfer{old.key.owner, old.identity.location, 11};
    };
    f.source.TransferCityByCulturalIdentity(first, free_id);
    auto& free = f.only(free_id);
    check(f.steps.front() == Step::losing && f.steps[1] == Step::transferring &&
          f.steps.back() == Step::rebelled && !f.world.diplomacy[0].occupying[3],
          "signals and former occupation recheck");
    check(f.free.cities.size() == 1 && f.free.cities[0].alive &&
          f.free.cities[0].urban_defenses == 11 && !free.identity.capital &&
          free.identity.accumulated[0].amount_q8 == 129, "NPC creation and pending influence");
    check(f.world.FindCity(free_id, first)->GetJustRebelledFrom() == 0 && f.updates.empty(),
          "inactive AI cannot resolve decision");
    check(f.notices == std::vector<Notice>{{0, 0xf44f1408, 0}, {2, 0x01084acd, free_id}},
          "loss and revealed third party notices");
    f.turns.players[1].human = true;
    f.notices.clear();
    city_transfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
    check(!f.free.cities[0].alive && f.world.FindCity(1, first)->GetJustRebelledFrom() == free_id &&
          f.notices == std::vector<Notice>{{free_id, 0xf44f1408, free_id},
              {1, 0x291bf084, 1}, {2, 0x01084acd, 1}}, "human choice and free city retirement");
    check(f.gameplay.calls == 0 && f.map_random.calls == 0, "no implicit RNG");
}

void ai_decisions() {
    for (bool allied : {false, true}) {
        Fixture f;
        auto& city = f.create(free_id);
        city.identity.accumulated = {{1, 418, false}};
        diplomacy::PlayerDiplomacy relations;
        relations.allied[free_id] = allied;
        f.world.diplomacy[1].relations = &relations;
        f.turns.players[1].active = true;
        city_transfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
        const Int owner = allied ? free_id : 1;
        auto& result = f.only(owner);
        check(f.updates == std::vector<Int>{1} && f.world.state(result).activation.just_rebelled_from == -1,
              "active AI resolves decision and updates blocker");
        check(allied ? result.identity.HasBeenRejectedByPlayer(1) : result.identity.accumulated.empty(),
              "AI command dispatch");
        check(f.notices.back() == Notice{2, 0x01084acd, owner}, "re-fetch by location after command");
    }
}

void activation() {
    Fixture f;
    const auto first_id = f.create().key.id;
    const auto second_id = f.create(0, {21,7}).key.id;
    f.turns.players[1].human = true;
    Roster roster{f.source};
    auto& manager = roster.manager;
    auto& owner = roster.grants;
    auto standalone = PlayerTurnManager::Initialize(owner.movement, roster);
    standalone.Reset();
    standalone.Uninitialize();
    check(&standalone.player == &owner.movement && &standalone.effects == &roster &&
          &manager.Gameplay() == &f.gameplay, "turn manager retains initialization bindings");
    std::array<GrowthBuilding,2> defs{};
    BorderExpansion border{f.map,f.gameplay};
    std::map<Hash, BuildingCompletion> completions;
    for (auto key : roster.CityOrder()) {
        auto* city = f.world.Find({0,key});
        completions.try_emplace(key, city->buildings, 0);
        city->turn.SetProjectProduction(true);
    }
    std::vector<Hash> visits;
    roster.city_inputs = [&](Record& city, ActivationCity&) {
        CityTurnInputs inputs{completions.at(city.key.id), border, {}, [] {}};
        inputs.growth.buildings = defs;
        inputs.activate_identity = [&, key=city.key.id] {
            auto* previous = roster.FindCity(first_id);
            check(previous && f.steps.empty(), "all city activations precede transfer");
            if (key == first_id) previous->transfer_player = free_id;
            else {
                check(previous->transfer_player == free_id, "first city's pending target");
                previous->transfer_player = 1;
            }
            visits.push_back(key);
        };
        return inputs;
    };
    bool maintained = false;
    roster.run = [&](ActivationStep step) {
        if (step == ActivationStep::resource_maintenance) {
            check(visits == std::vector{first_id,second_id} && !roster.FindCity(first_id) &&
                  roster.FindCity(second_id) && f.only(1).identity.owner == 1,
                  "deferred transfer before maintenance");
            maintained = true;
        }
    };
    auto& unit = owner.units.emplace(first, init::StartingUnit{0, 0, first}).first->second;
    unit.processed_turn = true;
    auto& movement = owner.movement.units[first];
    movement.base_moves = 2;
    movement.attacks_remaining = 0;
    movement.formation = first;
    auto& group = owner.movement.formations[first];
    group.members = {first};
    group.has_moved = true;
    manager.DoTurnActivate(true);
    check(maintained && f.free.cities.empty() && f.only(0).key.id == second_id &&
          !f.only(0).turn.GetProjectProduction() && f.world.FindCity(1,first)->GetJustRebelledFrom() == 0 &&
          roster.CityOrder().size() == 1 && f.ages.players[1].cities.size() == 1,
          "new recipient, roster and age views after the later city changes the target");
    check(!unit.processed_turn && movement.attacks_remaining == 1 && movement.remaining_q8 == 512 &&
          !group.has_moved && group.remaining_q8 == 512, "same activation restores the founding roster");
}

void dark_age() {
    Fixture f;
    f.create(0, center, true);
    f.create(0, {21, 7});
    f.create(0, {32, 10});
    f.game.players[0].difficulty = 0;
    f.ages.difficulties = {{0, 100}};
    f.ages.players[0].city_transfers = &f.source;
    f.ages.HandleDarkAgeCityLoss(0);
    check(f.only(0).identity.capital && f.ages.players[0].cities.size() == 1 &&
          f.ages.players[free_id].cities.size() == 2 && f.free.cities.size() == 2 &&
          f.world.pressure.cities.size() == 3 && f.gameplay.calls == 0, "era-driven transfers");
}

} // namespace

int main() {
    try {
        occupation();
        loyalty();
        transfer();
        pressure_and_failure();
        commands();
        rebellion();
        ai_decisions();
        activation();
        dark_age();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
