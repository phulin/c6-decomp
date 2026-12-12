#include "c6/monopolies.hpp"

#include "c6/builder.hpp"
#include "c6/city_transfer.hpp"
#include "c6/trade.hpp"

#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {

using namespace c6;
using namespace c6::monopolies;
namespace init = c6::initialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_rng;
    Map map{16, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    city_transfer::World transfers{cities};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules yields{map, defs};
    plot_yield::Player viewers[5]{};
    builder::World world{cities, yields};
    trade::Manager routes{map};
    Manager manager;
    bool active = true;
    Int checks = 0;
    Int allowance = 1;
    std::vector<Int> permissions;
    using Event = std::tuple<char, Int, Int, Int, Int>;
    std::vector<Event> events;

    Fixture() {
        game.allocation = {1, 0, 2, 3, 4};
        for (Int id : game.allocation) {
            config.slots[id].level = id < 3 ? init::major : religion::minor_level;
            config.slots[id].status = id == 0 ? 3 : 1;
            processor.players[id].valid = processor.players[id].alive = true;
            game.players[id].city_order = {0x10000};
            yields.players.slots[id] = {id, &viewers[id]};
            viewers[id].unlocked = std::vector<bool>(4);
        }
        game.InitializeLists();
        gameplay.Initialize(44);
        map_rng.Initialize(56);
        cities.plots.resize(map.GetPlotCount());
        constexpr Hash luxury = 0xa9f06a65;
        defs.resources = {{100, luxury, "A"}, {101, luxury, "B"},
                          {102, 0x5001, "C"}, {103, luxury, "D"}};
        world.definitions.resize(1);
        world.definitions[0].resources = {{0}, {1}, {2}, {3}};
        manager.world = &world;
        manager.cities = &transfers;
        manager.trade = &routes;
        manager.capability = [&](Hash hash) {
            check(hash == 0x10c40410, "mode hash");
            ++checks;
            return active;
        };
        manager.allowance = [&](Int player, Hash hash) {
            check(hash == 0x10c40410, "allowance hash");
            permissions.push_back(player);
            return allowance;
        };
        manager.gained = [&](Int player, Int type) { record('G', player, type); };
        manager.lost = [&](Int player, Int type) { record('L', player, type); };
        manager.Reset();
    }

    void record(char signal, Int player, Int type) {
        std::vector<ResourceMonopolySummary> snapshot;
        manager.GetResourceMonopolies(snapshot);
        events.emplace_back(signal, player, type, snapshot.at(type).player, snapshot.at(type).count);
    }

    plot_yield::Plot& deposit(Int index, Int player, Int resource, Hash city = 0x10000) {
        cities.plots.at(index).purchased = WorkerCityID{player, city};
        auto& plot = yields.plots.at(index);
        plot.owner = player;
        plot.resource = resource;
        plot.improvement = 0;
        world.tiles.at(index).resource_count = 5;
        return plot;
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
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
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

void TestGate() {
    Fixture f;
    auto& m = f.manager;
    check(m.IsActive() && m.IsAllowedToUse(0) && m.IsAllowedToUse(1) && m.IsAllowedToUse(64) &&
          f.permissions == std::vector<Int>{0}, "multiplayer only queries human allowances");
    f.allowance = 2;
    check(m.IsAllowedToUse(0), "second multiplayer allowance");
    f.allowance = 3;
    check(!m.IsAllowedToUse(0), "multiplayer denial");
    f.config.game_mode = 0xe9685ee7;
    f.permissions.clear();
    check(m.IsAllowedToUse(0) && f.permissions.empty(), "no local player");
    f.processor.local_player = 2;
    f.allowance = 2;
    check(!m.IsAllowedToUse(1) && f.permissions == std::vector<Int>{2}, "single player uses local ID");
    f.allowance = 1;
    check(m.IsAllowedToUse(0), "single player allowance");
    f.active = false;
    f.permissions.clear();
    check(!m.IsActive() && !m.IsAllowedToUse(1) && f.permissions.empty(), "inactive gate");
    Manager inactive;
    inactive.RecalculateValues();
    check(!inactive.IsActive(), "absent mode can run without initialized managers");
}

void TestControl() {
    Fixture f;
    auto& m = f.manager;
    f.game.players[0].city_order.push_back(0x20001);
    f.deposit(0, 0, 0);
    f.deposit(1, 0, 0).pillaged = true;
    f.deposit(2, 0, 0, 0x20001).improvement = -1;
    plot_yield::DistrictState district{2, true, false};
    f.yields.plots[2].district = &district;
    f.deposit(3, 0, 0, 0x30001);
    f.deposit(4, 0, 2);
    f.deposit(5, 0, 0).owner = 1;
    f.deposit(6, 0, -1);
    f.deposit(7, 0, 0);
    f.world.tiles[7].resource_count = 0;
    f.deposit(8, 3, 0).improvement = -1;
    f.deposit(9, 3, 1);
    f.deposit(10, 3, 2).pillaged = true;
    f.deposit(11, 4, 0);
    f.deposit(12, 1, 0);
    f.viewers[3].suzerain = 0;
    check(IsResourceExtractableAt(f.world, 0, f.map.GetPlot(0)) &&
          !IsResourceExtractableAt(f.world, 0, f.map.GetPlot(1)) &&
          !IsResourceExtractableAt(f.world, 0, nullptr), "extraction follows live tile and owner");
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 3 && m.GetNumControlledResources(0, 1) == 0 &&
          m.GetNumControlledResources(0, 2) == 2 && m.GetNumControlledResources(1, 0) == 1 &&
          m.GetNumControlledResources(3, 0) == 0, "one per deposit, plus visible minor copies");
    f.allowance = 0;
    f.yields.plots[0].pillaged = true;
    f.yields.plots[12].pillaged = true;
    district.pillaged = true;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 3 && m.GetNumControlledResources(1, 0) == 0,
          "denied row stays untouched, other rows cleared");
    f.allowance = 1;
    f.viewers[3].suzerain = 1;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 0 && m.GetNumControlledResources(0, 2) == 1 &&
          m.GetNumControlledResources(1, 0) == 0, "minor deposits alone cannot establish control");
    f.defs.conditions.push_back(plot_yield::Condition{102, true});
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 2) == 0, "hidden resource");
    f.viewers[0].unlocked[2] = true;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 2) == 1, "visibility change");
}

void TestThresholds() {
    Fixture f;
    auto& m = f.manager;
    f.deposit(0, 1, 0);
    f.deposit(1, 1, 2);
    m.CalculatePlayerControlledResources();
    check(!m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 0), "zero total");
    m.map_resources[0] = 3;
    check(m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 0), "floor vs ceiling");
    m.map_resources = {0, 0, 1, 0};
    check(m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 2), "broad query includes other classes");
    m.map_resources[0] = 1;
    m.parameters.required = 200;
    check(m.HasResourceMonopolyOf(1, 0) && !m.HasResourceMonopolyOf(0, 0), "one copy special case");
    m.parameters.required = 60;
    m.map_resources[0] = 256;
    for (Int i = 2; i < 154; ++i) f.deposit(i, 1, 0);
    m.CalculatePlayerControlledResources();
    check(m.HasResourceMonopolyOf(1, 0), "60 percent converts to 153/256 before multiplication");
    f.yields.plots[2].pillaged = true;
    m.CalculatePlayerControlledResources();
    check(!m.HasResourceMonopolyOf(1, 0), "one below Q8 threshold");
    check(!m.HasResourceMonopoly(-1) && !m.HasResourceMonopoly(64) && !m.HasResourceMonopolyOf(-1, 0) &&
          !m.HasResourceMonopolyOf(64, 0) && !m.HasResourceMonopolyOf(0, -1) &&
          !m.HasResourceMonopolyOf(0, 4), "invalid indices");
}

void TestTurn() {
    Fixture f;
    auto& m = f.manager;
    m.map_resources = {3, 1, 0, 0};
    f.deposit(0, 0, 0);
    f.deposit(1, 0, 0);
    f.deposit(2, 1, 1);
    m.RecalculateValues();
    using Events = std::vector<Fixture::Event>;
    check(f.events == Events{{'G', 0, 0, 0, 2}, {'G', 1, 1, 1, 1}} &&
          m.GetResourceMonopolyPlayer(0) == 0 && m.IsResourceMonopoly(1), "resource order and gain");
    check(m.GetResourceMonopolyPlayer(-1) == -1 && m.GetResourceMonopolyPlayer(4) == -1 &&
          !m.IsResourceMonopoly(-1) && !m.IsResourceMonopoly(4), "summary bounds");
    f.events.clear();
    f.deposit(3, 0, 0);
    m.CalculatePlayerControlledResources();
    m.CalculateResourceMonopolies();
    std::vector<ResourceMonopolySummary> snapshot(1);
    m.GetResourceMonopolies(snapshot);
    check(snapshot.size() == 5 && snapshot[0].player == -1 && snapshot[1].count == 3 && f.events.empty(),
          "same owner updates amount without signal, snapshot appends");
    f.deposit(0, 1, 0);
    f.deposit(1, 1, 0);
    f.yields.plots[2].pillaged = true;
    f.active = false;
    const auto checks = f.checks;
    m.RecalculateValues();
    check(f.checks == checks + 1 && f.events.empty() && m.GetNumControlledResources(0, 0) == 3 &&
          m.GetResourceMonopolyPlayer(1) == 1, "inactive skips both updates");
    f.active = true;
    m.OnResourceVisibilityChanged(nullptr, 0);
    m.OnResourceVisibilityChanged(&f.game.players[1], -1);
    check(f.checks == checks + 1, "visibility change preconditions");
    m.OnResourceVisibilityChanged(&f.game.players[1], 0);
    check(f.events == Events{{'L', 0, 0, 0, 3}, {'G', 1, 0, 1, 2}, {'G', 1, 1, -1, 0}},
          "transfer signals bracket write, outright loss uses gain slot after clear");
    f.events.clear();
    f.game.lists.majors = {0, 2};
    m.RecalculateValues();
    check(m.GetResourceMonopolyPlayer(0) == 1 && f.events.empty(), "absent owners are not swept");
    f.game.lists.majors = {1, 0, 2};
    m.parameters.required = 25;
    m.RecalculateValues();
    check(m.GetResourceMonopolyPlayer(0) == 0 && f.events == Events{{'L', 1, 0, 1, 2}, {'G', 0, 0, 0, 1}},
          "last qualifying player wins in roster order");
    check(f.gameplay.seed == 44 && f.gameplay.calls == 0 && f.map_rng.seed == 56 && f.map_rng.calls == 0,
          "no random draws");
}

void TestBusinesses() {
    Fixture f;
    auto& m = f.manager;
    m.industries = {{0, 2}, {0, 3, true}, {1, 2}};
    m.corporations = {{0, 2}, {1, 2}, {1, 3, true}};
    check(m.HasIndustry(0) && !m.HasIndustry(2) && !m.HasIndustry(-1) && m.HasIndustryOf(0, 3) &&
          !m.HasIndustryOf(1, 3) && !m.HasIndustryOf(-1, 3), "industry by owner and type");
    check(m.HasCorporation(1) && !m.HasCorporation(2) && !m.HasCorporation(-1) &&
          m.HasCorporationOf(1, 3) && !m.HasCorporationOf(0, 3) && !m.HasCorporationOf(-1, 3),
          "corporation by owner and type");
    check(m.GetCorporationPlayer(2) == 1 && m.GetCorporationPlayer(1) == -1, "last corporation match");
    check(m.GetNumIndustries(0, true) == 2 && m.GetNumIndustries(0, false) == 2 &&
          m.GetNumCorporations(1, true) == 2 && m.GetNumCorporations(1, false) == 2, "ignored filters");
}

void TestImprovements() {
    Fixture f;
    auto& m = f.manager;
    auto& data = f.deposit(0, 1, 0);
    data.improvement = -1;
    const auto* plot = f.map.GetPlot(0);
    const auto location = plot->location;
    m.map_resources[0] = 1;
    f.world.definitions[0].mode = builder::Mode::industry;
    f.world.calculate_monopolies = [&] { m.RecalculateValues(); };
    f.world.destroyed = [&](const Map::Plot& p, Int owner, Int type, bool pillaged) {
        m.OnImprovementDestroyed(&p, owner, type, pillaged);
    };
    f.world.SetImprovementType(plot, 0, 1, -1, false);
    check(m.IsResourceMonopoly(0), "builder completion refreshes monopoly");
    m.EstablishIndustry(-1, location);
    m.EstablishIndustry(1, init::invalid);
    m.EstablishIndustry(1, f.map.GetPlotXY(5));
    check(m.industries.empty(), "invalid owner, location, or resource");
    m.EstablishIndustry(1, location);
    m.EstablishIndustry(1, location);
    m.corporations = {{1, 0}, {1, 0, true}, {0, 0}};
    m.DeactivateIndustry(1, location);
    m.DeactivateCorporation(1, location);
    check(m.industries.size() == 2 && !m.industries[0].deactivated && !m.corporations[0].deactivated,
          "no persistent deactivation");
    m.industries[0].deactivated = m.corporations[0].deactivated = true;
    m.ReactivateIndustry(1, location);
    m.ReactivateCorporation(1, location);
    check(m.industries[0].deactivated && m.corporations[0].deactivated, "no persistent reactivation");
    data.pillaged = true;
    m.OnImprovementPillaged(plot, 0);
    check(!m.IsResourceMonopoly(0) && m.HasIndustryOf(1, 0), "pillaged extraction");
    data.pillaged = false;
    m.OnImprovementRepaired(plot, 0);
    check(m.IsResourceMonopoly(0) && m.HasIndustryOf(1, 0), "repaired extraction");
    m.RemoveIndustry(1, location);
    check(m.industries.size() == 1 && !m.industries[0].deactivated, "only first matching industry removed");
    f.world.SetImprovementType(plot, -1, -1, -1, false);
    check(!m.IsResourceMonopoly(0) && !m.HasIndustry(1), "removal after builder cleared tile");
    f.world.definitions[0].mode = builder::Mode::corporation;
    data.improvement = 0;
    m.OnImprovementRepaired(plot, 0);
    data.pillaged = true;
    m.OnImprovementPillaged(plot, 0);
    m.RemoveCorporation(1, location);
    check(m.corporations.size() == 2 && m.HasCorporation(1), "only first matching corporation removed");
    m.OnImprovementDestroyed(plot, 0, 0, true);
    check(!m.HasCorporation(1) && m.HasCorporation(0), "destroy uses plot owner");
    data.pillaged = false;
    m.OnImprovementPillaged(nullptr, -1);
    check(m.IsResourceMonopoly(0), "refresh precedes validation");
}

void TestBonuses() {
    Fixture f;
    auto& m = f.manager;
    m.map_resources = {5, 4, 0, 1};
    for (Int i = 0; i < 3; ++i) {
        f.deposit(i, 1, 0);
        f.deposit(i + 3, 1, 1);
    }
    f.deposit(6, 1, 3);
    f.deposit(7, 0, 1);
    m.RecalculateValues();
    check(m.GetGoldFromMonopolies(1) == 40 && m.GetGoldFromMonopolies(-1) == 0, "base, medium, maximum");
    check(m.GetTourismFromMonopolies(1) == 11 && m.GetTourismFromMonopolies(0) == 0 &&
          m.GetTourismFromMonopolies(-1) == 0, "foreign majors with zero control");
    m.industries = {{1, 0}};
    m.corporations = {{1, 0}, {1, 1, true}};
    check(m.GetTourismFromMonopolies(1) == 41, "independent industry and corporation bonuses");
    const WorkerCityID from{1, 1}, second{1, 2}, to{2, 3}, foreign{0, 4};
    f.routes.cities = {{from}, {second}, {to}, {foreign}};
    auto connect = [&](WorkerCityID start, WorkerCityID end) {
        f.routes.graph.AddPath(start, end, {0, 1});
        f.routes.graph.AddRoute(start, end, {});
    };
    connect(from, to);
    connect(second, to);
    connect(foreign, from);
    check(HasRouteTo(f.routes, 1, 2) && !HasRouteTo(f.routes, 2, 1), "route direction");
    check(m.GetGoldFromMonopolies(1) == 45 && m.GetGoldFromMonopolies(0) == 0,
          "once per outgoing partner, requires positive monopoly gold");
    m.map_resources[3] = 0;
    check(m.GetGoldFromMonopolies(1) == 20, "nonpositive map count skipped");
}

void TestReset() {
    Fixture f;
    auto& m = f.manager;
    ResourceMonopolySummary empty;
    check(empty.player == -1 && empty.count == 0, "default summary");
    m.map_resources = {1, 0, 0, 0};
    f.deposit(0, 1, 0);
    m.RecalculateValues();
    m.industries = m.corporations = {{1, 0}};
    std::vector<Int> totals{9};
    m.GetMapResources(totals);
    check(totals == std::vector<Int>{9, 1, 0, 0, 0} && m.GetNumResourceType(0) == 1, "map appends");
    std::vector<std::vector<Int>> counts{{9}};
    m.GetPlayerControlledResources(counts);
    check(counts.size() == 64 && counts[0].size() == 4 && counts[1][0] == 1, "control replaces output");
    m.Reset();
    check(m.GetNumResourceType(0) == 0 && !m.IsResourceMonopoly(0) && counts[1][0] == 1 &&
          m.GetNumControlledResources(1, 0) == 0 && m.industries.empty() && m.corporations.empty(),
          "reset clears every cache, copies independent");
}

} // namespace

int main() {
    try {
        TestGate();
        TestControl();
        TestThresholds();
        TestTurn();
        TestBusinesses();
        TestImprovements();
        TestBonuses();
        TestReset();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
