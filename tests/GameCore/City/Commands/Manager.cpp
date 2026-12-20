#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "PlotRows.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/Economic/Manager.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;
using Int = std::int32_t;
using Hash = std::uint32_t;
using Hex = FoundCity::CityHexspace;
using Record = GameCore::City::Instance;
constexpr PlotCoord center{18, 11}, target{19, 12};
constexpr WorkerCityID key{0, 65536}, donor{0, 131073};

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    CityTransfer::World transfers{cities};
    GameCore::AI::ValueManager worker_defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields worker_rules{map, worker_defs};
    py::Player worker_player{};
    std::map<Hash, std::vector<WorkerPlot>> plots{};
    WorkerYield focus[6]{{0}, {1}, {2}, {3}, {4}, {5}};
    Record& city = add(key, center);
    CityCommandContext context{transfers, city, focus};
    CityCommandManager commands{turns, nullptr, false, &context};
    std::vector<std::pair<PlotCoord, Int>> changes{};
    std::vector<Hash> allocations{};

    Record& add(WorkerCityID id, PlotCoord location) {
        auto& city = cities.players[id.owner].cities.try_emplace(id.id, id,
            grants.State(id.owner).religion).first->second;
        city.identity.location = location;
        city.city.population = 1;
        city.citizens.plots.resize(Hex::GetNumPlots());
        city.citizens.plots[0].ordinary = 1;
        return city;
    }
    GameCore::Map::Plot::CityAttributes& tile(PlotCoord location) { return cities.plots.at(map.GetPlotIndex(location)); }
    PlotCoord at(Int i) { return Hex::GetPlotFromCityIndex(map, city, i)->location; }
    void assign(PlotCoord location, WorkerCityID id) {
        auto& plot = tile(location);
        plot.owner = id.owner;
        plot.purchased = plot.working = id;
    }
    Fixture() {
        turns.phase = 0;
        turns.phases[0].segment->strategic = true;
        turns.players[0].active = turns.players[0].human = true;
        turns.local_player = 0;
        cities.plots.resize(map.GetPlotCount());
        worker_defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        worker_defs.terrains = PlotRows::terrains({{111}, {112}});
        worker_defs.terrain_changes = {{111, {py::food, 2}}, {112, {py::production, 4}}};
        worker_rules.players.slots[0] = {0, &worker_player};
        for (auto& plot : worker_rules.plots) plot.terrain = 0;
        for (Int i : {0, 1, 3}) assign(at(i), key);
        tile(center).city = true;
        tile(center).district = 0;
        city.citizens.plots[3].ordinary = city.citizens.assigned = 1;
        cities.workers = [&](Record& record) {
            auto& list = plots[record.key.id];
            list.resize(Hex::GetNumPlots());
            for (Int i = 0; i < static_cast<Int>(list.size()); ++i) {
                const auto* plot = Hex::GetPlotFromCityIndex(map, record, i);
                list[i].present = plot;
                if (!plot) continue;
                list[i].location = plot->location;
                list[i].working_city_matches = tile(plot->location).working == record.key;
                worker_rules.plots.at(plot->index).terrain = i == 3 ? 1 : 0;
            }
            WorkerInputs inputs{record.key, list, focus};
            inputs.food_surplus_q8 = [&, id = record.key.id] { allocations.push_back(id); return 0; };
            inputs.yield_rules = &worker_rules;
            inputs.report_workers = [&](WorkerCityID, PlotCoord location, Int count, Int) {
                changes.emplace_back(location, count);
            };
            return inputs;
        };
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
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, Simulation::Religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, Simulation::Religion::FaithItem, Int) override {}
    void Notify(Int, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(GameCore::City::Religion&, Int, Int) override {}
    void ReportReligion(const GameCore::City::Religion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Int, bool) const override {
        return 0;
    }
};

template<class Handler>
void check_handler(Hash hash, Int id) {
    auto handler = Handler::Create();
    check(handler->GetHash() == hash && handler->GetType() == -1, "factory identity before registration");
    const auto* installed = GameCore::City::Commands::Manager::XP2().GetHandler(id);
    check(dynamic_cast<const Handler*>(installed) && installed->GetType() == id &&
        installed->GetHash() == hash, "XP2 installed concrete handler");
    GameCore::City::Commands::Manager registry;
    registry.Register(std::move(handler));
    CityCommandRequests::Request request;
    request.type = 0;
    check(registry.MakeParameters(0, request) &&
        dynamic_cast<typename Handler::ClassParameters*>(request.parameters.get()), "typed payload");
    std::weak_ptr<CityCommandRequests::Parameters> weak = request.parameters;
    auto copy = request;
    request.parameters.reset();
    registry.UnregisterCommands();
    check(weak.use_count() == 1, "copied request outlives its handler");
    copy.parameters.reset();
    check(weak.expired(), "last request releases parameters");
}

void handler_lifetimes() {
    namespace commands = GameCore::City::Commands;
    check_handler<GameCore::City::Commands::RangeAttack>(CityCommand::range_attack, 1);
    check_handler<GameCore::City::Commands::SetFocus>(CityCommand::set_focus, 2);
    check_handler<GameCore::City::Commands::ManageCitizen>(CityCommand::manage_citizen, 3);
    check_handler<commands::XP1::Destroy>(CityCommand::destroy, 4);
    static_assert(std::is_abstract_v<commands::BaseHandler>);
    check_handler<commands::NameCity>(CityCommand::name_city, 7);
    check_handler<GameCore::City::Commands::SwapTileOwner>(CityCommand::swap_tile_owner, 6);

    Fixture f;
    GameCore::City::Commands::Manager registry;
    registry.RegisterSetFocus();
    commands::Destroy::Register(registry);
    CityCommandManager manager{f.turns, nullptr, false, &f.context, registry};
    auto& activation = f.transfers.state(f.city).activation;
    activation.SetJustRebelledFrom(-1);
    CityCommand reject{1, 4}, unknown{1, 99};
    check(dynamic_cast<commands::Destroy*>(registry.GetHandler(1)) &&
        manager.CanStart(reject), "base destroy accepts reject without rebellion");
    activation.SetJustRebelledFrom(2);
    activation.SetJustConqueredFrom(3);
    check(manager.Start(unknown) && activation.GetJustRebelledFrom() == 2 &&
        activation.GetJustConqueredFrom() == -1, "base disposition retains rebel state");
    registry.RegisterDestroy();
    check(dynamic_cast<commands::XP1::Destroy*>(registry.GetHandler(1)) &&
        registry.GetHandlerIDFromHash(CityCommand::destroy) == 1 && !registry.GetHandler(2),
        "XP1 replacement preserves the base ID");
    check(manager.Start(unknown) && activation.GetJustRebelledFrom() == -1 &&
        !manager.CanStart(reject), "XP1 clears rebellion and gates reject");
}

void registration() {
    Components::Context parent;
    Components::Game game(parent, {});
    check(!GameCore::City::Commands::Manager::Get(game) && !GameCore::City::Commands::Manager::Edit(game), "unbound commands");
    GameCore::City::Commands::Manager::RegisterComponent(game, "CityCommands", [] { return GameCore::City::Commands::Manager::CreateComponent().release(); });
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "CityCommands");
    auto* live = GameCore::City::Commands::Manager::Edit(game);
    check(live && live == GameCore::City::Commands::Manager::Get(game) &&
        game.city_commands_hash == GameCore::Utilities::MakeHash("CityCommands"), "live command factory");
    live->RegisterCommands();
    check(!live->GetHandler(0), "base registration empty");
    live->RegisterXP2();
    live->Reset();
    check(live->GetHandler(0) && GameCore::City::Commands::Manager::Get(game)->GetHandlerFromHash(CityCommand::purchase)
        == live->GetHandler(0), "reset preserves handlers");
    live->Initialize(&game);
    check(!live->parent, "command initialization ignores its parent argument");
    check(!live->GetHandlerFromHash(CityCommand::purchase), "initialize clears registrations");
    live->RegisterPurchase();
    live->Uninitialize();
    check(!live->GetHandler(0), "uninitialize clears handlers");
    {
        CityCommandRequests::SetFocus parameters;
        check(GameCore::City::Commands::SetFocus::EditParameters(&parameters) == &parameters &&
            GameCore::City::Commands::SetFocus::GetParameters(&parameters) == &parameters &&
            !GameCore::City::Commands::SetFocus::GetParameters(nullptr) && !GameCore::City::Commands::SetFocus::EditParameters(nullptr), "SetFocus parameter view");
    }
    {
        CityCommandRequests::ManageCitizen parameters;
        check(GameCore::City::Commands::ManageCitizen::EditParameters(&parameters) == &parameters &&
            GameCore::City::Commands::ManageCitizen::GetParameters(&parameters) == &parameters &&
            !GameCore::City::Commands::ManageCitizen::GetParameters(nullptr) && !GameCore::City::Commands::ManageCitizen::EditParameters(nullptr), "ManageCitizen parameter view");
    }
    {
        CityCommandRequests::SwapTileOwner parameters;
        check(GameCore::City::Commands::SwapTileOwner::EditParameters(&parameters) == &parameters &&
            GameCore::City::Commands::SwapTileOwner::GetParameters(&parameters) == &parameters &&
            !GameCore::City::Commands::SwapTileOwner::GetParameters(nullptr) && !GameCore::City::Commands::SwapTileOwner::EditParameters(nullptr), "SwapTileOwner parameter view");
    }
    Fixture f;
    GameCore::City::Commands::Manager registry;
    GameCore::City::Commands::Manager::Handler handler{CityCommand::purchase};
    handler.Register(8);
    check(handler.GetType() == 8 && handler.GetHash() == CityCommand::purchase, "handler fields");
    CityCommand request{7, 42};
    check(!GameCore::City::Commands::SetFocus::MakeRequest(registry, 0, true, request) &&
        !GameCore::City::Commands::ManageCitizen::MakeRequest(registry, target, request) &&
        !GameCore::City::Commands::SwapTileOwner::MakeRequest(registry, target, request) &&
        request.type == 7 && std::get<Int>(request.parameters) == 42, "failed lookups preserve request");
    registry.RegisterSetFocus();
    registry.RegisterManageCitizen();
    registry.RegisterSwapTileOwner();
    check(registry.GetHandlerIDFromHash(CityCommand::manage_citizen) == 1 &&
        registry.GetHandlerFromHash(CityCommand::swap_tile_owner) == registry.GetHandler(2) &&
        registry.GetHandler(0)->type == 0 && registry.GetHash(0) == CityCommand::set_focus &&
        registry.GetHash(static_cast<Int>(CityCommand::set_focus)) == CityCommand::set_focus &&
        registry.GetHash(3) == 0xffffffffu && !registry.GetHandler(-1) &&
        registry.GetHandlerIDFromHash(100) == -1 && !registry.GetHandlerFromHash(100), "registry lookup");
    std::string order;
    registry.Register({CityCommand::manage_citizen,
        [&](const auto&, const auto&, bool preview, CityCommandResults* results) {
            order += preview ? 'p' : 'v';
            if (results) results->plots.push_back(9);
            return preview;
        },
        [&](const auto&, const auto&) { order += 's'; return false; },
        [&](const auto&) { order += 'q'; return true; }});
    f.transfers.effects.update_blocking = [&](Int owner) { check(owner == 0, "blocker owner"); order += 'u'; };
    CityCommandManager manager{f.turns, nullptr, false, &f.context, registry};
    CityCommandResults result;
    check(GameCore::City::Commands::ManageCitizen::MakeRequest(registry, target, request) && request.type == 1 &&
        registry.GetHash(2) == CityCommand::swap_tile_owner, "replacement keeps original ID");
    f.turns.players[0].active = false;
    check(!manager.CanStart(request) && order.empty() && manager.CanStart(request, true, &result) &&
        result.plots == std::vector<Hash>{9}, "preview skips activation");
    f.turns.players[0].active = true;
    f.turns.phases[0].segment->strategic = false;
    check(!manager.CanStart(request) && manager.CanStart(request, true), "strategic gate");
    f.turns.phases[0].segment->strategic = true;
    manager.paused = true;
    check(!manager.CanStart(request) && manager.CanStart(request, true), "paused human");
    f.turns.players[0].human = false;
    check(!manager.CanStart(request) && !manager.Start(request) && order == "pppvsqu",
        "paused AI checks handler, unchecked start requests blocker even after local failure");
    registry.UnregisterCommands();
    check(!registry.GetHandler(1) && !registry.GetHandlerFromHash(CityCommand::manage_citizen) &&
        !manager.Start(request) && !manager.CanStart(request, true) && order == "pppvsqu", "clear both stores");
    registry.RegisterPurchase();
    registry.RegisterDestroy();
    check(registry.GetHandler(0)->GetHash() == CityCommand::purchase &&
        registry.GetHandler(1)->GetHash() == CityCommand::destroy, "XP2 purchase and XP1 destroy");
    const auto& stock = GameCore::City::Commands::Manager::XP2();
    constexpr Hash hashes[]{CityCommand::purchase, 0x8abcccc1, CityCommand::set_focus, CityCommand::manage_citizen,
        CityCommand::destroy, 0x28a1a8d9, CityCommand::swap_tile_owner, 0xd79111d4};
    for (Int i = 0; i < 8; ++i) check(stock.GetHash(i) == hashes[i], "stock register order");
    check(!f.commands.CanStart(CityCommand{5}, true) && !f.commands.Start(CityCommand{5}),
        "strike requires parameters and launch district");
}

void indexing() {
    Fixture f;
    for (PlotCoord origin : {center, PlotCoord{0, 10}, PlotCoord{43, 11}}) {
        f.city.identity.location = origin;
        for (Int i = 0; i < 37; ++i) {
            const auto* plot = Hex::GetPlotFromCityIndex(f.map, f.city, i);
            check(Hex::GetCityIndexFromPlot(f.map, f.city, *plot) == i, "inverse index through seams");
            check(Hex::GetCityIndexFromPlot(f.map, f.city, plot->location) == i,
                  "coordinate lookup follows current city location through seams");
        }
    }
    f.city.identity.location = {0, 0};
    Simulation::Map::LiveCityMap torus{44, 26, true, true};
    check(Hex::GetCityIndexFromPlot(torus, f.city, PlotCoord{0, 25}) == 3 &&
          Hex::GetCityIndexFromPlot(f.map, f.city, PlotCoord{0, 25}) == -1 &&
          Hex::GetCityIndexFromPlot(f.map, f.city, PlotCoord{0, -1}) == 3,
          "coordinate lookup uses wrap flags without resolving a map plot");
    check(Hex::GetCityIndexFromPlot(f.map, f.city, PlotCoord{4, 0}) == 41 &&
          Hex::GetCityIndexFromPlot(f.map, f.city, PlotCoord{5, 0}) == -1 &&
          !f.gameplay.calls && !f.map_rng.calls, "radius four limit without RNG");
    check(Hex::GetCityIndexFromPlot(center, {22, 11}, 44, 26, true, false) == 41 &&
        Hex::GetCityIndexFromPlot(center, {23, 11}, 44, 26, true, false) == -1 &&
        Hex::GetCityIndexFromPlot({0, 0}, {0, 25}, 44, 26, true, true) == 3, "fourth ring and Y seam");
}

void coordinate_workers() {
    Fixture f;
    f.city.identity.location = {0, 10};
    auto& citizens = f.city.citizens;
    citizens.plots[5].ordinary = 2;
    citizens.plots[5].forced = 1;
    check(citizens.GetPlotWorkers(f.map, {43, 10}) == 3 &&
          citizens.GetPlotWorkers(f.map, {0, 10}) == 1, "wrapped worker totals and center");
    check(citizens.IsPlotWorked(f.map, {43, 10}) && !citizens.IsPlotWorked(f.map, {4, 10}),
          "worked status follows the count");
    citizens.plots[5].ordinary = -2;
    check(!citizens.IsPlotWorked(f.map, {43, 10}), "negative totals do not count as worked");
    check(!citizens.GetPlotWorkers(f.map, {4, 10}) && !citizens.GetPlotWorkers(f.map, {5, 10}) &&
          !citizens.GetPlotWorkers(f.map, init::invalid) && !f.gameplay.calls && !f.map_rng.calls,
          "fourth ring has an index but no worker slot, outside and invalid targets have neither");
}

void plot_workers() {
    Fixture f;
    auto& citizens = f.city.citizens;
    f.city.identity.location = {0, 10};
    const auto* west = f.map.GetPlot(43, 10);
    const auto* fourth = f.map.GetPlot(4, 10);
    const auto* outside = f.map.GetPlot(5, 10);
    citizens.plots[5] = {2, 1};
    check(citizens.GetPlotWorkers(f.map, west) == 3 && !citizens.GetPlotWorkers(f.map, fourth) &&
          !citizens.GetPlotWorkers(f.map, outside) && !citizens.GetPlotWorkers(f.map, nullptr),
          "resolved worker totals use wrapped city indices and reject missing slots");
    check(citizens.IsPlotWorked(f.map, west) && !citizens.IsPlotWorked(f.map, fourth),
          "plot predicate reads both kinds of worker");
    citizens.plots[5] = {-2, 1};
    check(!citizens.IsPlotWorked(f.map, west), "negative plot total fails the positive test");
    check(citizens.GetPlotForcedWorkers(f.map, west) == 1 &&
          !citizens.GetPlotForcedWorkers(f.map, fourth) && !citizens.GetPlotForcedWorkers(f.map, outside) &&
          !citizens.GetPlotForcedWorkers(f.map, nullptr), "forced count excludes ordinary workers");
    check(citizens.IsPlotForceWorked(f.map, west) && !citizens.IsPlotForceWorked(f.map, fourth),
          "positive forced count despite a negative total");
    citizens.plots[5] = {2, -1};
    check(!citizens.IsPlotForceWorked(f.map, west) && citizens.IsPlotWorked(f.map, west),
          "positive total despite a negative forced count");
    check(!f.gameplay.calls && !f.map_rng.calls, "plot queries preserve RNG");
}

void wrapped_preview() {
    Fixture f;
    f.map = Simulation::Map::LiveCityMap{4, 8, true, false};
    f.city.identity.location = {0, 3};
    f.assign({2, 3}, key);
    auto& slots = f.city.citizens.plots;
    slots[9] = {0, 1};
    slots[15] = {2, 0};
    CityCommandResults results;
    check(f.at(9) == f.at(15) && f.context.GetManagedPlots(&results) &&
          results.plots == std::vector<Hash>{12, 14, 14} &&
          results.workers == std::vector<Int>{1, 1, 1} && results.forced == std::vector<Int>{0, 1, 1},
          "both visits to one wrapped plot read the same inverse index");
    check(slots[15].ordinary == 2 && !f.gameplay.calls && !f.map_rng.calls,
          "preview preserves the other slot and RNG");
}

void focus() {
    Fixture f;
    auto& ctx = f.context;
    auto& citizens = f.city.citizens;
    std::string order;
    ctx.center_district = {0, 42};
    ctx.report_command = [&](WorkerCityID city, WorkerCityID district, Hash hash, Int value) {
        check(city == key && district == ctx.district.value_or(ctx.center_district) &&
            hash == CityCommand::set_focus && value == 0, "completion identifies district and hash");
        order += 'c';
    };
    f.turns.local_player = 1;
    ctx.BaseStart(CityCommand::set_focus);
    check(order.empty(), "nonlocal completion suppressed");
    f.turns.local_player = 0;
    ctx.BaseStart(CityCommand::set_focus);
    ctx.district = WorkerCityID{0, 45};
    ctx.report_focus = [&](Hash hash, WorkerCityID id) {
        check(hash == 0xe808a01e && id == key && !f.allocations.empty(), "focus after assignment");
        order += 'f';
    };
    CityCommand request{2};
    check(GameCore::City::Commands::SetFocus{}.CanStart(f.commands, request, false, nullptr) && !GameCore::City::Commands::SetFocus{}.Start(f.commands, request),
        "missing parameters pass preview and skip execution");
    GameCore::City::Commands::SetFocus::SetParameters(request, 1, false);
    const auto p = std::get<CityCommand::Focus>(request.parameters);
    check(!p.mode && p.yield == 1 && !p.enabled && !GameCore::City::Commands::SetFocus::UpdatesEndTurnBlockingState(), "focus fields");
    check(GameCore::City::Commands::SetFocus::MakeRequest(f.commands.handlers, 0, true, request) && request.type == 2 &&
        f.commands.CanStart(request) && f.commands.Start(request), "registered focus");
    check(ctx.IsYieldFavored(0) && !ctx.IsYieldDisfavored(0) && citizens.GetPlotIndexWorkers(1) == 1 &&
        order == "cfc", "favored food");
    request.parameters = CityCommand::Focus{8, 0, true};
    check(GameCore::City::Commands::SetFocus{}.Start(f.commands, request) && ctx.IsYieldFavored(0) && ctx.IsYieldDisfavored(0) &&
        citizens.GetPlotIndexWorkers(3) == 1 && order == "cfcfc", "nonzero mode changes independent flag");
    ctx.SetDisfavoredYield(0, false);
    ctx.SetFavoredYield(0, true);
    check(!ctx.IsYieldDisfavored(0) && citizens.GetPlotIndexWorkers(1) == 1 && order == "cfcfcff",
        "unchanged flag still reallocates and reports");
}

void force() {
    Fixture f;
    auto& citizens = f.city.citizens;
    auto inputs = f.context.Workers();
    auto& district = f.plots[key.id][1];
    district.district = district.district_complete = true;
    district.district_slots = 3;
    f.city.city.population = 2;
    citizens.ForceWorkerToPlot(-1, f.city.city, inputs);
    citizens.ForceWorkerToPlot(37, f.city.city, inputs);
    check(f.allocations.empty(), "out of bounds ignored");
    citizens.ForceWorkerToPlot(1, f.city.city, inputs);
    citizens.ForceWorkerToPlot(1, f.city.city, inputs);
    citizens.ForceWorkerToPlot(3, f.city.city, inputs);
    check(citizens.GetPlotForcedWorkers(1) == 2 && !citizens.GetPlotForcedWorkers(3) &&
        f.allocations.size() == 2, "all citizens already locked on other tile");
    citizens.ForceWorkerToPlot(1, f.city.city, inputs);
    check(!citizens.GetPlotForcedWorkers(1) && f.allocations.size() == 3, "cycle at available population");
    district.district_slots = 1;
    citizens.ForceWorkerToPlot(1, f.city.city, inputs);
    citizens.ForceWorkerToPlot(1, f.city.city, inputs);
    check(!citizens.GetPlotForcedWorkers(1) && f.allocations.size() == 5, "cycle at tile capacity");
    citizens.ForceWorkerToPlot(0, f.city.city, inputs);
    check(!citizens.GetPlotForcedWorkers(0) && f.allocations.size() == 6, "zero capacity still reallocates");
}

void recorded_citizen() {
    Fixture f;
    auto& ctx = f.context;
    auto& citizens = f.city.citizens;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
    defs.terrains = PlotRows::terrains({{111}, {112}});
    defs.terrain_changes = {{111, {py::food, 2}}, {111, {py::production, 2}},
        {112, {py::food, 2}}, {112, {py::production, 2}}, {112, {py::gold, 2}}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    py::Player player{};
    rules.players.slots[0] = {0, &player};
    py::CityState state{key, f.map.GetPlotIndex(center), &f.city.buildings};
    for (Int i = 0; i < 37; ++i) {
        state.plots.push_back(f.map.GetPlotIndex(f.at(i)));
        rules.plots.at(state.plots.back()).terrain = i == 3 ? 1 : 0;
    }
    const auto workers = f.cities.workers;
    f.cities.workers = [&](Record& city) {
        auto inputs = workers(city);
        inputs.yield_rules = &rules;
        return inputs;
    };
    CityYields rates{f.city.city, citizens, f.city.queue, rules, state};
    rates.effects[2].change = 5;
    rates.effects[3].change = 2;
    rates.effects[4].change = 1;
    const auto yields = [&] {
        std::array<Int, 6> values{};
        for (Int i = 0; i < 6; ++i) values[i] = rates.GetYield(i);
        return values;
    };
    f.gameplay.Initialize(3017048674u);
    f.gameplay.calls = 601;
    f.gameplay.SetSynchronous(true);
    CityCommand request;
    GameCore::City::Commands::ManageCitizen::SetParameters(request, target);
    const auto params = std::get<CityCommand::Location>(request.parameters);
    check(params.kind == 5 && params.plot == target && !GameCore::City::Commands::ManageCitizen::UpdatesEndTurnBlockingState(),
        "citizen fields");
    check(GameCore::City::Commands::ManageCitizen::MakeRequest(f.commands.handlers, target, request) && request.type == 3 &&
        f.at(1) == target && yields() == std::array{1024, 1024, 1792, 640, 332, 0}, "archived before");
    const auto* requested = f.map.GetPlot(target);
    const auto* previous = f.map.GetPlot(f.at(3));
    check(!citizens.IsPlotWorked(f.map, target) && citizens.IsPlotWorked(f.map, f.at(3)) &&
          !citizens.IsPlotForceWorked(f.map, requested), "worker queries before the switch");
    CityCommandResults results;
    check(ctx.GetManagedPlots(&results) && results.plots == std::vector<Hash>{502, 547, 459} &&
        results.workers == std::vector<Int>{1, 0, 1} && results.capacities == std::vector<Int>{0, 1, 1} &&
        results.forced == std::vector<Int>{0, 0, 0}, "ordered managed plots include center");
    check(f.commands.CanStart(request, false, &results) && f.commands.CanStart(request) && f.changes.empty(),
        "archived admission twice");
    std::string order;
    ctx.report_managed = [&](WorkerCityID id, PlotCoord where) {
        check(id == key && where == center && f.changes.size() == 3, "manage reports city after worker changes");
        order += 'm';
    };
    ctx.report_command = [&](WorkerCityID, WorkerCityID, Hash hash, Int) {
        check(hash == CityCommand::manage_citizen, "managed command hash");
        order += 'c';
    };
    check(f.commands.Start(request) && order == "mc" && citizens.GetPlotIndexWorkers(1) == 1 &&
        citizens.GetPlotForcedWorkers(1) == 1 && citizens.GetPlotIndexWorkers(3) == 0 &&
        yields() == std::array{1024, 1024, 1280, 640, 332, 0}, "archived worker switch and after yields");
    check(citizens.IsPlotWorked(f.map, target) && !citizens.IsPlotWorked(f.map, f.at(3)) &&
          citizens.IsPlotForceWorked(f.map, requested) && citizens.GetPlotWorkers(f.map, requested) == 1 &&
          citizens.GetPlotForcedWorkers(f.map, requested) == 1 && !citizens.GetPlotWorkers(f.map, previous),
          "plot and coordinate queries see forced assignment and ordinary removal");
    check(f.changes == std::vector<std::pair<PlotCoord, Int>>{{target, 1}, {target, 1}, {f.at(3), 0}},
        "immediate forced change, then ordinary snapshot comparison");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.gameplay.resets &&
        !f.gameplay.locks && f.gameplay.sync == 1, "recorded gameplay stream");
    check(GameCore::City::Commands::ManageCitizen{}.CanStart(f.commands, request, true, &results) &&
        results.forced == std::vector<Int>{0, 1, 0}, "preview reports updated locks");
    GameCore::City::Commands::ManageCitizen::SetParameters(request, {30, 11});
    check(GameCore::City::Commands::ManageCitizen{}.CanStart(f.commands, request, false, nullptr) && GameCore::City::Commands::ManageCitizen{}.Start(f.commands, request) &&
        order == "mcmc" && f.allocations.size() == 1, "outside hexspace still reports completion");
    GameCore::City::Commands::SwapTileOwner::SetParameters(request, target);
    check(!GameCore::City::Commands::ManageCitizen{}.CanStart(f.commands, request, false, &results) &&
        !GameCore::City::Commands::ManageCitizen{}.Start(f.commands, request) && !GameCore::City::Commands::ManageCitizen{}.Start(f.commands, {}) &&
        order == "mcmc", "wrong kind or missing parameters");
}

void swap_rules() {
    Fixture f;
    auto& ctx = f.context;
    auto& old = f.add(donor, {22, 11});
    auto& tile = f.tile(target);
    bool adjacent = false, other_center = false;
    ctx.CheckSwapNeighbor(nullptr, adjacent, other_center);
    ctx.CheckSwapNeighbor(f.map.GetPlot(center), adjacent, other_center);
    check(adjacent && !other_center, "own center counts only as adjacency");
    f.tile({22, 11}).city = true;
    ctx.CheckSwapNeighbor(f.map.GetPlot({22, 11}), adjacent, other_center);
    check(adjacent && other_center, "other center veto persists");
    check(!ctx.CanSwapPlotFromCity({-1, -1}) && !ctx.CanSwapPlotFromCity(target), "invalid or owned");
    f.assign(target, {1, 9});
    check(!ctx.CanSwapPlotFromCity(target), "missing donor");
    f.add({1, 9}, {0, 0});
    check(!ctx.CanSwapPlotFromCity(target), "different player");
    f.assign(target, donor);
    check(ctx.CanSwapPlotFromCity(target), "working tile eligible");
    auto& state = f.transfers.state(old).activation;
    state.SetJustConqueredFrom(1);
    check(!ctx.CanSwapPlotFromCity(target), "recent conquest");
    state.SetJustConqueredFrom(-1);
    old.identity.occupied = true;
    f.transfers.diplomacy[0].no_penalties = true;
    check(!ctx.CanSwapPlotFromCity(target), "raw occupation");
    old.identity.occupied = false;
    tile.district = 3;
    check(!ctx.CanSwapPlotFromCity(target), "district");
    tile.district = -1;
    auto& neighbor = f.tile({20, 12});
    neighbor.city = true;
    check(!ctx.CanSwapPlotFromCity(target), "adjacent to different city");
    neighbor.city = false;
    check(ctx.CanSwapPlotFromCity(target), "previous ring veto does not persist into the next query");
    f.assign({18, 14}, donor);
    check(!ctx.CanSwapPlotFromCity({18, 14}), "missing common border");
    f.assign({18, 15}, donor);
    f.assign({18, 14}, key);
    check(!ctx.CanSwapPlotFromCity({18, 15}), "outside three rings");
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{f.map, defs};
    GameCore::Map::Improvement::Builder builder{f.cities, yields};
    builder.definitions.resize(1);
    ctx.improvements = builder.definitions;
    tile.improvement = 0;
    auto& improvement = builder.definitions.front();
    improvement.one_per_city = true;
    check(!ctx.CanSwapPlotFromCity(target), "one per city");
    improvement.one_per_city = false;
    improvement.mode = Builder::Mode::industry;
    GameCore::Game::Economic::Manager economic;
    ctx.economic = &economic;
    economic.world = &builder;
    check(ctx.CanSwapPlotFromCity(target), "inactive economic mode");
    economic.capability = [](Hash) { return true; };
    economic.allowance = [](Int, Hash) { return 1; };
    check(!ctx.CanSwapPlotFromCity(target), "industry");
    improvement.mode = Builder::Mode::corporation;
    check(!ctx.CanSwapPlotFromCity(target), "corporation");
    improvement.mode = Builder::Mode::ordinary;
    check(ctx.CanSwapPlotFromCity(target), "ordinary improvement");
}

void swaps() {
    Fixture f;
    auto& ctx = f.context;
    auto& old = f.add(donor, {21, 11});
    CityCommand request;
    CityCommandResults results{{99}, {7}};
    GameCore::City::Commands::SwapTileOwner::SetParameters(request, target);
    const auto p = std::get<CityCommand::Location>(request.parameters);
    check(p.kind == 6 && p.plot == target && !GameCore::City::Commands::SwapTileOwner::UpdatesEndTurnBlockingState(),
        "swap parameters");
    check(GameCore::City::Commands::SwapTileOwner::MakeRequest(f.commands.handlers, center, request) && request.type == 6 &&
        !GameCore::City::Commands::SwapTileOwner{}.CanStart(f.commands, request, false, &results) && results.plots.front() == 99,
        "empty result untouched");
    f.assign(target, donor);
    const auto second = f.at(2);
    f.assign(second, donor);
    auto& tile = f.tile(target);
    f.assign({20, 12}, key);
    old.turn.culture.plots_acquired = 4;
    const auto index = Hex::GetCityIndexFromPlot(f.map, old, *f.map.GetPlot(target));
    check(index > 0 && index < 37, "shared tile within both cities");
    old.citizens.plots[index].forced = 1;
    check(GameCore::City::Commands::SwapTileOwner{}.CanStart(f.commands, request, true, &results) &&
        results.plots == std::vector<Hash>{99}, "preview does not write result");
    check(f.commands.CanStart(request, false, &results) && results.plots == std::vector<Hash>{547, 503} &&
        results.workers == std::vector<Int>{7} && !f.commands.Start(request), "query any, execute selected");
    ctx.SwapPlotFromCity(center);
    check(f.allocations.empty() && tile.purchased == donor, "culture revalidates");
    Int reports = 0;
    ctx.report_command = [&](WorkerCityID id, WorkerCityID, Hash hash, Int) {
        check(id == key && hash == CityCommand::swap_tile_owner && f.allocations.size() == 2,
            "swap completion follows both cities");
        ++reports;
    };
    GameCore::City::Commands::SwapTileOwner::SetParameters(request, target);
    check(f.commands.Start(request) && tile.purchased == key && tile.working == key &&
        old.turn.culture.plots_acquired == 3 && f.city.turn.culture.plots_acquired == 1 &&
        !old.citizens.GetPlotForcedWorkers(index) && f.allocations == std::vector<Hash>{key.id, donor.id} &&
        reports == 1, "live annex and reallocation order");
    check(!GameCore::City::Commands::SwapTileOwner{}.Start(f.commands, request) && !GameCore::City::Commands::SwapTileOwner{}.Start(f.commands, {}) &&
        reports == 1, "stale request and absent parameters");
    ctx.report_command = {};
    GameCore::City::Commands::ManageCitizen::SetParameters(request, second);
    check(!GameCore::City::Commands::SwapTileOwner{}.CanStart(f.commands, request, false, nullptr) && GameCore::City::Commands::SwapTileOwner{}.Start(f.commands, request) &&
        f.tile(second).purchased == key, "only swap validation tests the kind");
}
} // namespace

int main() {
    handler_lifetimes();
    registration();
    indexing();
    coordinate_workers();
    plot_workers();
    wrapped_preview();
    focus();
    force();
    recorded_citizen();
    swap_rules();
    swaps();
    std::cout << "City command checks passed\n";
}
