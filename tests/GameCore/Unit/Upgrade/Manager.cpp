#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/Effects/UnitProgression.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameEffects/Effects/Treasury.hpp"
#include "GameEffects/Effects/Bonuses.hpp"

#include <array>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::UnitUpgrade;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

constexpr PlotCoord center{18, 11};
constexpr Id warrior = 21, sword = 33;
constexpr std::size_t count = 35;
constexpr Hash first = 65536, old_id = 131073, new_id = 196610;

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, Combat::HealthEffects, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Unit::Manager lifetime{cities};
    init::GrantPlayer& player = Init();
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, count> stats_defs{};
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, stats_defs};
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, count> defs{};
    UnitTraining training{defs, costs, nullptr};
    CityTraining live{grants, stats, 0, first, center};
    GameCore::Player::Resources resources{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 100}}};
    ResourceClimate climate;
    std::array<PromotionUnitType, count> classes{};
    std::array<PromotionType, 10> promotions{};
    PlayerPromotions pool{gameplay, 5, classes, promotions};
    struct Flags { bool ready = false, notify = false; };
    std::map<Hash, Flags> flags;
    std::map<Hash, GameCore::Unit::Experience> experience;
    GameCore::Unit::Upgrade::Manager manager{lifetime, training, live, climate, *this, *this,
                    [this](Unit& u) -> GameCore::Unit::Experience& { return xp(u); }};

    GameCore::Unit::Experience& xp(Unit& unit) {
        auto& state = flags[unit.id];
        return experience.try_emplace(unit.id, unit, unit.health, pool, state.ready, state.notify).first->second;
    }

    init::GrantPlayer& Init() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, init::major};
        processor.players[0].valid = true;
        grants.types.resize(count);
        return grants.State(0);
    }

    Fixture() {
        game.grants = &grants;
        gameplay.Initialize(3017048674u);
        gameplay.SetSynchronous(true);
        gameplay.calls = 601;
        stats.player = &player;
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
        cities.plots.resize(map.GetPlotCount());
        for (Hash i = 0; i < count; ++i) {
            auto& row = grants.types[i];
            row.hash = 0x10000 + i;
            row.base_moves = 2;
            row.combat = i == 0 ? 0 : i == warrior ? 20 : 35;
        }
        grants.types[warrior].hash = 0xe9b57b30;
        grants.types[sword].hash = 0x74833954;
        grants.types[warrior].upgrades = {sword};
        costs.entries.resize(count);
        costs.entries[warrior].cost = 40;
        costs.entries[sword].cost = 90;
        costs.entries[sword].resource_cost = 20;
        defs[sword].resource_cost = 20;
        defs[sword].strategic_resource = 0;
        training.resources = &resources;
        training.creation = &live;
        resources.Stock()[0].amounts[0] = 100;
        climate.definitions[0] = {0, 0};
        const WorkerCityID key{0, first};
        auto& tile = cities.plots.at(map.GetPlotIndex(center));
        tile.owner = 0;
        tile.city = true;
        tile.purchased = key;
        cities.players[0].cities.try_emplace(first, key, player.religion);
        grants.Create(0, 0);
        grants.InitUnit(0, warrior, center);
        player.movement.units.at(old_id).activity = ops::awake;
    }

    Unit& old() { return player.units.at(old_id); }
    void Send(Simulation::Movement::Event) override {}
    void Kill(Combat::MeleeUnit& u, bool delay, Id player) override { lifetime.Kill(u, delay, player); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    std::vector<Hash> command_events{};
    void Send(Id owner, Hash id, ops::Event event) override {
        if (event.type == UnitCommands::command_started) {
            check(owner == 0 && id == old_id, "completion identifies the old unit");
            command_events.push_back(event.subtype);
        }
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
};

namespace bt = GameCore::AI::BehaviorTree;

struct UpgradeTree : Fixture {
    CityTransfer::World world{cities};
    CityTransfer::Player cityPlayer{world, 0};
    CityTransfer::Roster roster{cityPlayer};
    GameCore::AI::Control::Manager control;
    GameCore::AI::CityManager citiesAI{roster};
    GameCore::AI::Military military;
    UnitOwner::Manager owners{lifetime, live, *this, *this, manager.experience};
    DismissalCommands::State dismissal{owners, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    Components::Context parent;
    Components::NameCatalog names;
    Components::Game components{parent, {}};
    NpcUnit view;
    bt::Manager trees;
    GameCore::Player::Instance& owner = game.players[0];
    GameCore::AI::Economic& budget = citiesAI.economy;
    static constexpr GameCore::AI::Control::ControlPriority priority{3};

    UpgradeTree() {
        static_assert(sizeof(bt::UpgradeUnitsData) == 16);
        config.slots[0].status = 1;
        config.slots[0].level = Religion::minor_level;
        processor.players[0].active = true;
        owner.id = 0;
        owner.game = &game;
        owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        owner.ai_control = &control;
        owner.military_ai = &military;
        owner.behavior_trees = &trees;
        control.Initialize(&owner);
        citiesAI.Initialize(control);
        view.record = &old();
        control.units.push_back(&view);
        commands.worlds.dismissal = &dismissal;
        commands.Initialize();
        commands.RegisterXP2Upgrade();
        game.commands = &commands;
        game.components = &components;
        components.unit_upgrade_index = components.GetComponentCount();
        components.AddComponent(std::make_unique<GameCore::Unit::Upgrade::Manager>(manager), "UnitUpgrade");
        player.treasury.SetGoldBalance(200 * 256);
        bt::BehaviorTree::InitializeUpdateFunctions();
        trees.grants = &grants;
        trees.Initialize(&owner);
    }

    ~UpgradeTree() { trees.Uninitialize(); }
};

void economic_spending(UpgradeTree& f) {
    using GameCore::FixedPoint;
    using GameCore::RouteTypes;
    using enum GameCore::AI::Economic::SAVINGS_TYPE;
    auto& budget = f.owner.GetEconomicAI();
    auto& treasury = f.player.treasury;
    const auto& fields = budget.m_syncArchive.variables;
    check(fields.size() == 14 && fields[0].name == "m_priority" && fields[11].name == "m_savings" &&
          fields[12].name == "m_managedContracts" && fields.back().name == "m_tradeManager" &&
          !fields.back().dirty, "economic archive registers ordered fields before startup");
    check(!budget.IsInitialized() && budget.GetOwner() == GameCore::PlayerTypes{0} &&
          budget.tradeManager().bestRoad() == RouteTypes{-1}, "economic owner and initial road");
    budget.UnlockNewTradeRoute(RouteTypes{3});
    budget.UnlockNewTradeRoute(RouteTypes{1});
    budget.tradeManager().UnlockNewRoute(RouteTypes{-1});
    check(budget.tradeManager().bestRoad() == RouteTypes{3}, "road unlock keeps the signed maximum");

    GameCore::Game::GreatPeople people;
    people.classes.resize(1);
    people.present.push_back({0, -1, 0, 0});
    budget.bindSavings({1, 1, 1, 1}, GameCore::YieldTypes{2}, people);
    check(budget.Initialize(&f.owner) && budget.IsInitialized(), "bind city-state economic listener");
    check(fields[11].dirty && fields.back().dirty && !fields[12].dirty,
          "initialization edits accounts and trade before contract processing");
    auto activate = [&] { f.owner.GetSignals().turn_activate.Emit(3, true); };
    f.owner.GetSignals().turn_activate.Emit(2, true);
    f.owner.GetSignals().turn_activate.Emit(3, false);
    for (auto level : {init::major, init::barbarian, init::free_cities}) {
        f.config.slots[0].level = level;
        activate();
    }
    check(budget.balance() == 0, "skip wrong priority, repeats and unsupported actors");
    f.config.slots[0].level = Religion::minor_level;
    f.owner.GetSignals().unit_created.Emit(&f.old());
    check(f.old().controller == UINT32_MAX, "trade listener ignores ordinary units");
    f.grants.types[warrior].trader = true;
    f.owner.GetSignals().unit_created.Emit(&f.old());
    check(f.old().GetAiController() == 0, "new trader goes to the economic controller");
    treasury.SetGoldBalance(800 * 256 + 3);
    activate();
    const auto& accounts = budget.savings();
    check(accounts[0].raw == 250 * 256 + 3 && accounts[1] == 200 && accounts[2] == 150 && accounts[3] == 200,
          "expansion cap and three Q8 remainder ticks go to slush");
    people.present.clear();
    activate();
    check(accounts[0].raw == 450 * 256 + 3 && accounts[3] == 0, "unavailable classes release their reserves");
    budget.Spend(50, EXPANSION_SAVING);
    check(accounts[2] == 100 && accounts[0].raw == 450 * 256 + 3, "spend from the selected account first");
    budget.Spend(FixedPoint::FromRaw(230 * 256 + 2), PURCHASE_SAVING);
    check(accounts[1] == 0 && accounts[0].raw == 420 * 256 + 1 && budget.balance().raw == 520 * 256 + 1 &&
          treasury.GetGoldBalance() == 800 * 256 + 3 && !budget.CanAfford(1, PURCHASE_SAVING, FixedPoint{0.5f}),
          "fractional shortfall reduces slush, cached balance and future affordability only");
    budget.Spend(500, SLUSH_FUND);
    check(accounts[0] == 0 && budget.balance().raw == 20 * 256 + 1, "slush alias reads the updated account");
    budget.Uninitialize();
    activate();
    check(!budget.IsInitialized() && budget.balance().raw == 20 * 256 + 1 &&
          budget.tradeManager().bestRoad() == RouteTypes{3}, "detach listener without clearing unlocked road");
    budget.bindSavings({1, 1, 1, 1}, GameCore::YieldTypes{2}, people);
    check(budget.Initialize(&f.owner), "rebind the economic listener");
    f.config.slots[0].status = 3;
    budget.setSavings({0, 6, 10, 0});
    budget.balance() = 16;
    treasury.SetGoldBalance(8 * 256);
    activate();
    check(accounts[0] == 0 && accounts[1] == 0 && accounts[2] == 8 && budget.deficitTurns() == 1,
          "clipped deficit drains purchase savings first and a human skips dismissal");
    treasury.SetGoldBalance(0);
    activate();
    check(std::ranges::equal(accounts, std::array<FixedPoint, 4>{}) && budget.deficitTurns() == 2,
          "negative residual at zero treasury clears every account");
    budget.Uninitialize();
    check(f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u, "budget operations leave gameplay RNG untouched");
}

void economic_maintenance(UpgradeTree& f) {
    auto& budget = f.budget;
    auto& treasury = f.player.treasury;
    GameCore::Player::Influence influence;
    PlayerUpkeep upkeep{f.techs, f.player.techs, treasury, f.culture, f.player.culture, influence, f.resources};
    std::array<UnitUpkeep, count> costs{};
    costs[warrior] = {3, 1, 0, 0};
    upkeep.gold.units = costs;
    f.roster.manager.upkeep = &upkeep;
    GameCore::Game::GreatPeople people;
    const GameCore::YieldTypes gold{2};
    budget.bindSavings({0, 1, 0, 0}, gold, people);
    check(budget.Initialize(&f.owner), "initialize maintenance budget");
    using Status = GameCore::AI::OffTurnProcessingStatus;
    GameCore::City::Gold cities[]{{2 * 256}, {5 * 256}};
    upkeep.gold.cities = cities;
    upkeep.gold.beliefs_q8 = 256;
    upkeep.gold.tokens_q8 = 3 * 256;
    upkeep.gold.tributaries_q8 = 256;
    upkeep.gold.tributaries_percent_q8 = 10 * 256;
    upkeep.gold.great_people_percent_q8 = 15 * 256;
    auto& signals = f.owner.GetSignals();
    int polls = 0;
    auto poll = [&] { ++polls; return Status::PROCESSED_STOP; };
    check(signals.off_turn_processing.Dispatch(GameCore::AI::ShouldContinueFunction{poll}) &&
          budget.incomeBreakdown() == std::array<GameCore::FixedPoint, 5>{7, 1, 4, 3, 3},
          "off-turn analysis separates gold sources, percentages and maintenance");
    check(budget.DoOffTurn(poll) == Status::NOT_PROCESSED && polls == 1, "one analysis per turn");
    upkeep.gold = {.units = costs};
    check(signals.start_new_turn.Dispatch(f.priority) && budget.DoOffTurn(poll) == Status::PROCESSED_STOP &&
          polls == 2 && budget.incomeBreakdown() == std::array<GameCore::FixedPoint, 5>{0, 0, 0, 0, 3},
          "new turn resets the economic guard before the next continuation");
    treasury.SetGoldBalance(8 * 256);
    auto activate = [&] { budget.DoTurnActivate(f.priority, true); };
    activate();
    treasury.SetMaintDiscountPerUnit(3);
    budget.DestroyUnitsForMaintenance(1);
    check(f.view.record, "discount covers the entire maintenance cost");
    treasury.SetMaintDiscountPerUnit(0);
    f.old().controller = 1;
    budget.DestroyUnitsForMaintenance(3);
    check(f.view.record, "assigned units protected from maintenance dismissal");
    f.old().controller = UINT32_MAX;
    f.old().health.damage = 1;
    check(!treasury.DoTaxForGold(upkeep.gold), "deficit stays above bankruptcy");
    activate();
    check(f.view.record && budget.balance() == 5 && budget.savings()[1] == 5 && budget.YieldBonus(gold).raw == 156 &&
          budget.deficitTurns() == 0, "negative last income boosts gold even when the delete command rejects");
    f.old().health.damage = 0;
    check(!treasury.DoTaxForGold(upkeep.gold), "deficit stays above bankruptcy");
    activate();
    check(!f.view.record && !f.player.FindByID(old_id) && budget.balance() == 2 && treasury.GetGoldBalance() == 2 * 256 &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u, "deficit deletes the live unit without a gold refund or RNG");
    treasury.SetGoldBalance(0);
    activate();
    check(budget.balance() == 0 && budget.savings()[1] == 0, "zero balance clears remaining savings");
    budget.Uninitialize();
    f.roster.manager.upkeep = nullptr;
}

void military_veterans(UpgradeTree& f, bool namedBeforeUpgrade) {
    using GameCore::Game::NameManager;
    GameCore::AI::GrandStrategic strategy;
    f.owner.grand_strategic_ai = &strategy;
    f.military.Initialize(&f.owner);
    f.grants.experience = f.manager.experience;
    f.names.unit_names = {{"PREFIX_ALL", "P"}, {"PREFIX_ALL", "Q"}};
    f.components.name_manager_index = f.components.GetComponentCount();
    f.components.AddComponent(NameManager::CreateComponent(f.cities, f.names), "NameManager");
    auto& names = *NameManager::Edit(f.components);
    names.Reset();
    auto& rows = strategy.GetUnitProduction().m_offenseUnits;
    rows.resize(2);
    rows[0].UnitType = GameCore::UnitTypes{warrior};
    rows[1].UnitType = GameCore::UnitTypes{sword};
    rows[0].RawEfficiency = rows[1].RawEfficiency = GameCore::FixedPoint{1};
    auto activate = [&](int priority = 2, bool firstActivation = true) {
        f.owner.GetSignals().turn_activate.Emit(priority, firstActivation);
    };
    auto& xp = f.xp(f.old());
    SetLevel(xp, 2);
    activate();
    SetLevel(xp, 3);
    SetLevel(f.xp(f.player.units.at(first)), 4); // Civilian
    activate(3);
    activate(2, false);
    f.config.slots[0].status = 3;
    activate();
    f.config.slots[0].status = 1;
    xp.SetVeteranName(0);
    activate();
    xp.SetVeteranName(-1);
    check(f.gameplay.calls == 601 && f.old().veteran_name.empty(), "veteran eligibility guards");
    int reports = 0;
    xp.report = [&](Hash event, int value) {
        check(event == 0xa479f83f && value == -1 && f.old().veteran_name == "{LOC_UNITNAME_BASE_TEMPLATE << {P} << {S}}" &&
              f.old().operations.IsDelayedDeath() == !namedBeforeUpgrade, "first name stored before report");
        ++reports;
    };
    if (namedBeforeUpgrade) {
        activate();
        check(f.gameplay.calls == 602 && f.gameplay.seed == 184651763u && !reports && f.old().veteran_name.empty(),
              "missing suffix spends only the prefix draw");
    }
    f.names.unit_names.emplace_back("SUFFIX_ALL", "S");
    names.Reset();
    if (namedBeforeUpgrade) activate();
    ++rows[1].RawEfficiency.raw;
    f.budget.balance() = 200;
    f.budget.setSavings({100, 100, 0, 0});
    activate();
    auto* next = f.player.FindByID(new_id);
    check(next && f.xp(*next).GetLevel() == 3 && f.old().operations.IsDelayedDeath() && reports == 1 &&
          next->veteran_name == (namedBeforeUpgrade ? f.old().veteran_name : "{LOC_UNITNAME_BASE_TEMPLATE << {Q} << {S}}") &&
          f.player.units.at(first).veteran_name.empty(), "upgrade preserves a name or visits both combat slots in order");
    activate();
    check(f.gameplay.calls == (namedBeforeUpgrade ? 604u : 605u) &&
          f.gameplay.seed == (namedBeforeUpgrade ? 2245938985u : 1585210030u) && !f.map_random.calls && reports == 1,
          "generated names suppress further draws and reports");
    f.military.Uninitialize();
    f.owner.grand_strategic_ai = nullptr;
}

void military_upgrade(UpgradeTree& f) {
    using GameCore::FixedPoint;
    using enum GameCore::AI::Economic::SAVINGS_TYPE;
    GameCore::AI::GrandStrategic strategy;
    f.owner.grand_strategic_ai = &strategy;
    f.military.bind(f.owner);
    auto& rows = strategy.GetUnitProduction().m_offenseUnits;
    rows.resize(2);
    rows[0].UnitType = GameCore::UnitTypes{warrior};
    rows[1].UnitType = GameCore::UnitTypes{sword};
    rows[0].RawEfficiency = rows[1].RawEfficiency = FixedPoint{1};
    f.budget.balance() = 110;
    f.budget.setSavings({55, 55, 0, 0});
    auto affordable = [&] { return f.budget.CanAfford(110, PURCHASE_SAVING, FixedPoint{0.5f}); };
    check(affordable(), "exact purchase share and total");
    --f.budget.savings()[0].raw;
    check(!affordable(), "combined budget one Q8 tick short");
    ++f.budget.savings()[0].raw;
    auto activate = [&] { f.military.DoTurnActivate(GameCore::AI::Control::ControlPriority{2}, true); };
    activate();
    check(!f.old().operations.IsDelayedDeath(), "equal efficiency skips the upgrade");
    ++rows[1].RawEfficiency.raw;
    ++f.budget.savings()[0].raw;
    --f.budget.savings()[1].raw;
    activate();
    check(!affordable() && f.budget.balance().raw == 110 * 256, "slush cannot exceed half the upgrade cost");
    --f.budget.savings()[0].raw;
    ++f.budget.savings()[1].raw;
    f.config.slots[0].status = 3;
    activate();
    check(f.budget.balance().raw == 110 * 256, "human retains purchase savings");
    f.config.slots[0].status = 1;
    f.military.DoTurnActivate(GameCore::AI::Control::ControlPriority{3}, true);
    f.military.DoTurnActivate(GameCore::AI::Control::ControlPriority{2}, false);
    check(f.budget.balance().raw == 110 * 256, "wrong priority and repeat activation skip upgrades");
    GameCore::Game::GreatPeople people;
    f.budget.bindSavings({1, 1, 0, 0}, GameCore::YieldTypes{2}, people);
    check(f.budget.Initialize(&f.owner), "initialize live budget before military activation");
    f.owner.GetSignals().turn_activate.Emit(3, true);
    check(f.budget.balance() == 200 && f.budget.savings()[1] == 100 && affordable(), "economic priority funds upgrade");
    activate();
    auto* next = f.player.FindByID(new_id);
    check(next && next->type == sword && f.old().operations.IsDelayedDeath() &&
          f.budget.balance() == 90 && f.budget.savings()[0] == 90 && f.budget.savings()[1] == 0 &&
          !affordable() && f.player.treasury.GetGoldBalance() == 90 * 256 && f.gameplay.calls == 601,
          "one positive Q8 tick upgrades through the command, leaving a shared balance without RNG");
    f.owner.GetSignals().turn_activate.Emit(3, true);
    check(f.budget.savings()[0] == 90 && !affordable(), "matching treasury does not credit the spent gold again");
    f.budget.Uninitialize();
    f.owner.grand_strategic_ai = nullptr;
}

void upgrade_tree(UpgradeTree& f) {
    using enum bt::ACTION_STATE;
    using enum bt::NODE_SHAPE;
    using enum bt::NODE_TYPE;
    auto& tree = f.trees.install(8, "Upgrade Units", 2, f.priority);
    auto& search = tree.editDefinitions()[0];
    search = {NS_DECISION, NT_FINDUNIT, {bt::FindUnitsData{}}};
    auto& action = tree.editDefinitions()[1];
    action = {NS_LEAF, NT_UPGRADE_UNITS, {bt::UpgradeUnitsData{}}};
    auto* flags = tree.EditBlackboard().GetList<bool>(bt::DataTypes::BOOL_DATA);
    search.Data.get<bt::FindUnitsData>().UpgradeableUnits.Initialize(flags, int(bt::DataTypes::BOOL_DATA), flags->emplace(true));
    check(bt::UpgradeUnitsNode::Update(action.Data, f.owner, tree) == BT_FAILURE, "no controlled unit");
    check(tree.UpdateNode(0, f.owner, search, tree.editDecisions()[0]) == BT_SUCCESS &&
          f.old().controller == tree.GetControlId(), "recruited visible upgrade");
    check(tree.UpdateNode(1, f.owner, action, tree.editDecisions()[1]) == BT_SUCCESS, "upgrade leaf registered");

    auto& budget = f.owner.GetEconomicAI();
    check(&budget == &f.budget, "shared purchase and upgrade savings");
    budget.balance() = 110;
    budget.setSavings({5, 20, 100, 0});
    f.config.slots[0].status = 3;
    bt::UpgradeUnitsNode::Execute(action.Data, tree, f.trees, f.owner);
    check(f.view.record && budget.balance().raw == 110 * 256, "human does not act");
    f.config.slots[0].status = 1;
    check(!budget.TryUpgradeUnit(&f.old()) && budget.savings()[0].raw == 5 * 256, "fallback requires strictly greater balance");
    ++budget.balance().raw;
    f.processor.players[0].active = false;
    check(!budget.TryUpgradeUnit(&f.old()) && budget.balance().raw == 1 &&
          std::ranges::equal(budget.savings(), std::array<GameCore::FixedPoint, 4>{0, 0, 15, 0}), "fallback drains in order before inactive turn rejection");
    f.processor.players[0].active = true;
    auto& moves = f.player.movement.units.at(old_id).remaining_q8;
    const auto saved = moves;
    moves = 0;
    budget.balance() = 120;
    budget.setSavings({80, 40, 0, 0});
    check(!budget.TryUpgradeUnit(&f.old()) && budget.savings()[0].raw == 10 * 256 && !budget.savings()[1].raw &&
          budget.balance() == 10 && f.player.treasury.GetGoldBalance() == 200 * 256 &&
          !budget.CanAfford(110, GameCore::AI::Economic::SAVINGS_TYPE::PURCHASE_SAVING, 1) &&
          f.gameplay.calls == 601, "movement rejection retains the debit and blocks another upgrade");
    moves = saved;
    budget.balance() = 110;
    budget.setSavings({70, 40, 0, 0});
    tree.editActions()[1] = BT_SUCCESS;
    tree.DoGameCoreActions(f.priority);
    auto* next = f.player.FindByID(new_id);
    check(next && next->type == sword && next->processed_turn && f.old().operations.IsDelayedDeath() &&
          f.player.treasury.GetGoldBalance() == 90 * 256 && !budget.balance().raw &&
          !budget.savings()[0].raw && !budget.savings()[1].raw, "registered action upgrades at exact combined savings");
    check(f.resources.Stock()[0].amounts[0] == 100 && f.gameplay.calls == 601, "minor stock and RNG unchanged");

    auto* replacement = f.control.findUnit(new_id);
    check(f.control.units.size() == 2 && f.control.findUnit(old_id) == &f.view && f.view.record == &f.old() &&
          replacement && replacement->record == next && replacement->controller == UINT32_MAX &&
          replacement->location == center, "delayed source and unassigned replacement have distinct live views");
    bt::UpgradeUnitsNode::Execute(action.Data, tree, f.trees, f.owner);
    check(f.control.units.size() == 2 && f.control.findUnit(new_id) == replacement &&
          bt::UpgradeUnitsNode::Update(action.Data, f.owner, tree) == BT_FAILURE, "repeat skips delayed source");
    f.experience.erase(old_id);
    check(f.lifetime.DoDelayedDeath(f.old()) && !f.view.record && !f.control.findUnit(old_id) &&
          f.control.units.size() == 1 && f.control.units.front() == replacement, "retire source at final destruction");
    f.grants.types[sword].upgrades = {34};
    check(tree.UpdateNode(0, f.owner, search, tree.editDecisions()[0]) == BT_FAILURE,
          "processed replacement cannot be recruited immediately");
    f.roster.manager.SetProcessedTurn(new_id, false);
    check(tree.UpdateNode(0, f.owner, search, tree.editDecisions()[0]) == BT_SUCCESS &&
          next->controller == tree.GetControlId() && replacement->controller == next->controller,
          "subsequent search recruits replacement through the live control roster");
    f.experience.erase(new_id);
    check(f.lifetime.Kill(next, false, -1) && f.control.units.empty() && f.control.upgradeViews.empty(),
          "immediate destruction retires owned replacement storage");
}

void creation_control(UpgradeTree& f) {
    using Priority = GameCore::AI::Control::ControlPriority;
    auto& control = f.control;
    auto& signal = f.owner.GetSignals().unit_created;
    auto& moving = f.player.movement.units.at(old_id);
    const auto moves = moving.GetMovesRemaining();
    check(!signal.Empty() && control.IsDoneTurn() && moves > 0, "minor creation listener registered");
    f.processor.players[0].active = false;
    control.OnUnitCreated(&f.old());
    f.processor.players[0].active = true;
    f.config.slots[0].status = 3;
    signal.Emit(&f.old());
    check(control.IsDoneTurn() && !f.old().HasProcessedTurn() && moving.GetMovesRemaining() == moves,
          "inactive and currently human owners leave the unit and priority alone");
    f.config.slots[0].status = 1;
    signal.Emit(&f.old());
    check(control.priority == 0 && moving.GetMovesRemaining() == moves && !f.old().HasProcessedTurn(),
          "empty controller list still reopens the final priority");
    control.priority = 3;
    GameCore::AI::Control::Callbacks callbacks;
    auto* first = control.CreateController(&callbacks);
    check(first && first->GetID() == 0x10000, "first controller after initialization");
    f.old().SetAiController(first->GetID());
    control.units.clear();
    control.FreeUnits(first->GetID());
    check(f.old().GetAiController() == UINT32_MAX, "controller release includes live units without views");
    control.units.push_back(&f.view);
    signal.Emit(&f.old());
    check(control.priority == 3 && !f.old().HasProcessedTurn(), "nonzero recruit priority leaves movement available");
    control.CreateController(&callbacks)->SetRunPriority(Priority{0});
    control.CreateController(&callbacks)->SetRunPriority(Priority{0});
    signal.Emit(&f.old());
    check(control.priority == 3 && f.old().HasProcessedTurn() && !moving.GetMovesRemaining(),
          "first zero recruit priority processes without rewinding an active poll");
    control.Uninitialize();
    check(signal.Empty() && !control.IsInitialized() && control.controllers.FirstFree() == 2 &&
          control.controllers.Generation() == 0x30000, "uninitialize detaches the listener and retains free slots");
    control.Initialize(&f.owner);
    check(control.CreateController(&callbacks)->GetID() == 0x10000, "initialization resets slots and generation");
    control.Uninitialize();
    {
        GameCore::AI::Control::Manager temporary;
        temporary.Initialize(&f.owner);
        temporary.Initialize(&f.owner);
        check(!signal.Empty(), "reinitialized control attached");
    }
    check(signal.Empty(), "destruction leaves no stale registration");
}

void creation_upgrade(UpgradeTree& f, bool xp2) {
    auto& control = f.control;
    GameCore::AI::Control::Callbacks callbacks;
    control.CreateController(&callbacks)->SetRunPriority(GameCore::AI::Control::ControlPriority{0});
    std::string order;
    auto game = f.game.GetSignals().unit_created.SubscribeHandle([&](auto* unit, const auto* city) {
        check(unit && !city && unit->GetID() == new_id && !unit->GetLocation().IsValid() &&
              !unit->HasProcessedTurn() && f.old().operations.IsDelayedDeath(), "creation precedes placement");
        order += 'G';
    });
    f.roster.processed = [&](unsigned id) {
        check(id == new_id && f.player.units.at(id).HasProcessedTurn() &&
              f.player.movement.units.at(id).GetMovesRemaining() > 0 && control.IsDoneTurn(),
              "processed report precedes movement exhaustion and priority change");
        order += 'R';
    };
    auto player = f.owner.GetSignals().unit_created.SubscribeHandle([&](auto* unit) {
        check(unit->HasProcessedTurn() && !unit->GetLocation().IsValid() && control.priority == 0 &&
              !f.player.movement.units.at(unit->GetID()).CanMove() &&
              f.player.treasury.GetGoldBalance() == 200 * 256, "owner listener before placement and payment");
        order += 'P';
    });
    auto initialized = f.game.GetSignals().unit_initialized.SubscribeHandle([&](auto* unit, const auto* city) {
        check(!city && unit->GetLocation() == center && unit->HasProcessedTurn(), "post-placement game signal");
        order += 'I';
    });
    f.manager.notify = [&](Event e, Unit&) {
        check(e != Event::processed, "late setter cannot repeat the processed transition");
        if (e == Event::upgraded) order += 'U';
    };
    auto* next = xp2 ? f.manager.StartXP2(f.old()) : f.manager.Start(f.old());
    check(next && order == (xp2 ? "GRPU" : "GRPIU") && f.gameplay.calls == 601 &&
          control.findUnit(new_id)->record == next, "replacement event order and unchanged RNG");
}

void upgrade_failed_view(UpgradeTree& f) {
    int calls = 0;
    auto listener = f.owner.GetSignals().unit_created.SubscribeHandle([&](auto* unit) {
        check(!unit, "occupied slot dispatches a null result");
        ++calls;
    });
    GameCore::AI::Control::Callbacks callbacks;
    f.control.CreateController(&callbacks)->SetRunPriority(GameCore::AI::Control::ControlPriority{0});
    check(!f.grants.Create(0, warrior, UINT32_MAX, {.id = old_id}) && calls == 1 &&
          !f.old().HasProcessedTurn() && f.control.IsDoneTurn(), "failed slot leaves the existing unit untouched");
    f.grants.types[warrior].upgrades.clear();
    check(!f.manager.StartXP2(f.old()) && calls == 1 && f.old().operations.IsDelayedDeath() &&
          f.control.units.size() == 1 && f.control.findUnit(old_id) == &f.view && f.control.upgradeViews.empty(),
          "failed creation retains only the delayed source");
    f.experience.erase(old_id);
    f.player.DestroyUnitSlots();
    check(!f.view.record && f.control.units.empty(), "full roster teardown retires delayed source");
}

void upgrade_dismissals(UpgradeTree& f) {
    auto& tree = f.trees.install(9, "Upgrade Units", 1, f.priority);
    auto& leaf = tree.editDefinitions()[0];
    leaf = {bt::NODE_SHAPE::NS_LEAF, bt::NODE_TYPE::NT_UPGRADE_UNITS, {bt::UpgradeUnitsData{}}};
    auto execute = [&] { bt::UpgradeUnitsNode::Execute(leaf.Data, tree, f.trees, f.owner); };
    f.view.controller = f.old().controller = tree.GetControlId();
    f.player.treasury.SetGoldBalance(0);
    execute();
    check(f.view.record && !f.old().processed_turn, "visible resource upgrade is kept");
    f.defs[sword].strategic_resource = -1;
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
    tile.owner = 1;
    execute();
    check(f.view.record && !f.old().processed_turn, "visible foreign upgrade is kept");
    tile.owner = 0;
    f.old().health.damage = 1;
    execute();
    check(f.view.record && !f.old().processed_turn, "damaged unit cannot be deleted");
    f.old().health.damage = 0;
    auto* flags = tree.EditBlackboard().GetList<bool>(bt::DataTypes::BOOL_DATA);
    auto& flag = leaf.Data.get<bt::UpgradeUnitsData>().CanDelete;
    flag.Initialize(flags, int(bt::DataTypes::BOOL_DATA), flags->emplace(false));
    execute();
    check(f.view.record && !f.old().processed_turn, "explicit delete veto");
    f.grants.types[warrior].upgrades.clear();
    execute();
    check(f.view.controller == UINT32_MAX && f.old().controller == UINT32_MAX && f.old().processed_turn,
          "no upgrade releases and processes even with deletion disabled");
    f.view.controller = f.old().controller = tree.GetControlId();
    f.grants.types[warrior].upgrades = {sword};
    leaf.Data.UninitializeData(leaf.NodeType);
    flag = {};
    execute();
    check(!f.player.FindByID(old_id) && f.control.units.empty() && !f.view.record, "default deletion on own plot");
}

void upgrade_surplus(UpgradeTree& f) {
    auto& tree = f.trees.install(10, "Upgrade Units", 1, f.priority);
    auto& leaf = tree.editDefinitions()[0];
    leaf = {bt::NODE_SHAPE::NS_LEAF, bt::NODE_TYPE::NT_UPGRADE_UNITS, {bt::UpgradeUnitsData{}}};
    f.view.controller = f.old().controller = tree.GetControlId();
    auto execute = [&] { bt::UpgradeUnitsNode::Execute(leaf.Data, tree, f.trees, f.owner); };
    for (int i = 1; i < 10; ++i) f.grants.InitUnit(0, warrior, {i, 1});
    SetLevel(f.xp(f.old()), 1);
    execute();
    check(f.player.GetNumUnitsOfType(warrior) == 10 && f.view.record, "ten resource units protected");
    f.grants.InitUnit(0, warrior, {10, 1});
    SetLevel(f.xp(f.old()), 2);
    execute();
    check(f.player.GetNumUnitsOfType(warrior) == 11 && f.view.record, "experienced surplus protected");
    SetLevel(f.xp(f.old()), 1);
    execute();
    check(!f.player.FindByID(old_id) && f.player.GetNumUnitsOfType(warrior) == 10, "unfunded level one surplus deleted");
}

void prices() {
    Fixture f;
    UnitUpgrade::Rules rules;
    auto quote = [&](Id discount = 0, Id formation = 0) {
        return rules.GetUpgradeCost(f.grants, f.costs, 0, warrior, sword, discount, formation, &f.old());
    };
    check(quote() == 110 && quote(2, 1) == 215 && quote(7, 2) == 305, "base, corps, army");
    f.player.treasury.SetUnitUpgradeDiscountPercent(33);
    rules.divisor = 1;
    check(quote() == 73, "truncate Q8 after discount");
    f.player.treasury.SetUnitUpgradeDiscountPercent(0);
    rules.net_percent = 51;
    check(quote() == 60, "truncate net before gold conversion");
    f.costs.entries[sword].cost = 10;
    f.grants.economic = Economic{150};
    check(quote() == 15 && quote(1) == 22, "raw comparison and adjusted minimum");
    f.old().levied = true;
    f.player.treasury.SetLeviedUnitUpgradeDiscountPercent(50);
    check(quote(1) == 11, "levy applies after ordinary minimum");
    rules.levy_minimum = 12;
    check(quote(1) == 18, "speed-adjusted levy minimum");
    check(rules.GetUpgradeCost(f.grants, f.costs, 0, warrior, -1, 0, 0, nullptr) == 0, "no target");
    f.config.slots[0].level = init::barbarian;
    check(quote() == 0, "barbarian quote");
}

void registered_managers() {
    Fixture f;
    Components::Context context;
    using Commands = GameCore::Unit::Commands::Manager;
    using Expansion = GameCore::XP2::Unit::Commands::Manager;
    using Operations = UnitOperations::Registry;
    using Operation = GameCore::Unit::Operations::Upgrade;
    using Upgrades = GameCore::Unit::Upgrade::Manager;
    const auto hash = Operation::GetOperationHash();
    const UnitOperations::Definitions rows({{hash}, {0x77777777}, {ops::skip_hash}, {ops::move_to_hash}});
    GameCore::XP2::Game::Instance game{context, [](Components::Group, std::string_view) {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = [&](std::string_view name) -> GameCore::Game::CreateComponentFunc {
        if (name == "ObjectPairing" || name == "UnitCommands") return {};
        if (name == "UnitOperations") return [&] { return Operations::CreateComponent(rows).release(); };
        if (name == "UnitUpgrade") return [&] {
            return Upgrades::CreateComponent(f.lifetime, f.training, f.live, f.climate, f, f, f.manager.experience).release();
        };
        return Test::GameFactory(name);
    };
    game.RegisterComponents();
    using GameCore::Utilities::MakeHash;
    check(game.pairing_index == 2 && game.unit_commands_index == 3 && game.unit_operations_index == 4 &&
          game.unit_upgrade_index == 5 && game.pairing_hash == MakeHash("ObjectPairing") &&
          game.unit_commands_hash == MakeHash("UnitCommands") && game.unit_operations_hash == MakeHash("UnitOperations") &&
          game.unit_upgrade_hash == MakeHash("UnitUpgrade"), "XP2 component slots and names");
    check(!GameCore::ObjectPairing::Manager::Get(game) && !Commands::Edit(game) && !Operations::Get(game) &&
          !GameCore::Unit::Upgrade::Manager::Edit(game), "registration alone creates no live managers");
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* pairs = GameCore::ObjectPairing::Manager::Edit(game);
    auto* commands = dynamic_cast<Expansion*>(Commands::Edit(game));
    auto* operations = Operations::Edit(game);
    auto* upgrades = GameCore::Unit::Upgrade::Manager::Edit(game);
    check(pairs && pairs == GameCore::ObjectPairing::Manager::Get(game) && commands && commands == Commands::Get(game) &&
          operations && operations == Operations::Get(game) && upgrades && upgrades == GameCore::Unit::Upgrade::Manager::Get(game),
          "read and write access share the four registered components");
    check(pairs->archive_id == 0x11ffff && !pairs->parent && !upgrades->parent && !pairs->GetNumChildren({GameCore::PlayerTypes(0), 1, GameCore::Player::ComponentID::UNIT}) &&
          !commands->GetHandler(0) && !operations->SlotCount() &&
          operations->GetHandlerIDFromHash(ops::skip_hash) == -1, "fresh managers before initialization");
    f.game.components = &game;
    unsigned replacements = 0;
    commands->factory = [&](Hash key, bool xp2) -> std::unique_ptr<GameCore::Unit::Commands::BaseHandler> {
        if (key == UnitCommands::upgrade && xp2) {
            check(commands->GetHandlerIDFromHash(key) == 15 &&
                  dynamic_cast<GameCore::Unit::Commands::Upgrade*>(commands->GetHandler(15)) &&
                  !dynamic_cast<GameCore::Unit::Commands::XP2::Upgrade*>(commands->GetHandler(15)) &&
                  operations->GetHandlerIDFromHash(ops::skip_hash) == 2, "operation pass precedes replacement");
            ++replacements;
        }
        return nullptr;
    };
    f.game.InitializeComponents();
    check(pairs->parent == &game && upgrades->parent == &game && &upgrades->grants == &f.grants &&
          &upgrades->RequireExecution(0).live == &f.live &&
          f.game.operations == operations && f.game.commands == commands, "borrow the game-owned managers");
    check(replacements == 1 && commands->GetHandlerIDFromHash(UnitCommands::upgrade) == 15 &&
          dynamic_cast<GameCore::Unit::Commands::XP2::Upgrade*>(commands->GetHandler(15)),
          "XP2 replaces the base Upgrade command in place");
    auto* upgrade = dynamic_cast<Operation*>(operations->GetHandler(0));
    check(operations->SlotCount() == 4 && operations->GetHandlerIDFromHash(hash) == 0 &&
          upgrade && &upgrade->resolve(0) == upgrades && !operations->GetHandler(1) &&
          dynamic_cast<GameCore::Unit::Operations::SkipTurn*>(operations->GetHandler(2)) &&
          operations->GetHandlerIDFromHash(ops::move_to_hash) == 3, "definition IDs and live Upgrade operation");
    const UnitOperations::Worlds worlds{.upgrades = [&](Id) -> Upgrades& { return f.manager; }};
    f.game.operation_worlds = &worlds;
    game.UninitializeComponents();
    check(!commands->GetHandler(0) && operations->SlotCount() == 0, "teardown clears game registries");
    f.game.InitializeComponents();
    upgrade = dynamic_cast<Operation*>(operations->GetHandler(0));
    check(replacements == 2 && upgrade && &upgrade->resolve(0) == &f.manager,
          "supplied operation world takes precedence on reinitialization");
}

void lifecycle_and_discounts() {
    Fixture f;
    auto& manager = f.manager;
    auto& unit = f.old();
    Components::Context context;
    Components::Game game{context, {}};
    manager.Reset();
    check(!manager.parent, "reset before attachment");
    manager.Initialize(&game);
    manager.Initialize(nullptr);
    manager.Uninitialize();
    check(manager.parent == &game, "null initialization and no-op teardown retain game");
    unit.veteran.discount = 2;
    manager.Reset();
    check(manager.parent == &game && unit.veteran.discount == 2, "reset preserves live owner");
    unit.veteran.discount = 0;

    Simulation::Test::GrantAmountFixture live{f};
    auto resource = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount>(live, nullptr);
    check(resource->Apply(live.recipient, 0) && !f.player.GetUpgradeCostModifier(), "numeric default");
    live.definition->arguments = {{"Amount", "25.99609375"}};
    check(resource->Initialize(live.params) && resource->Apply(live.recipient, 0) &&
          f.player.GetUpgradeCostModifier() == 64 && manager.GetUpgradeResourceCost(unit) == 15,
          "player effect changes the live resource quote");
    check(resource->Remove(live.recipient, 0) && manager.GetUpgradeResourceCost(unit) == 20, "resource discount removed");
    live.definition->arguments.front().value = "1";
    check(resource->Initialize(live.params) && resource->Apply(live.recipient, 0) && resource->Remove(live.recipient, 0) &&
          f.player.GetUpgradeCostModifier() == -1, "fractional percent loss on opposite signed deltas");
    live.definition->arguments.front().value = "-0.00390625";
    check(resource->Initialize(live.params) && resource->Apply(live.recipient, 0) &&
          f.player.GetUpgradeCostModifier() == -4 && resource->Remove(live.recipient, 0) &&
          f.player.GetUpgradeCostModifier() == -2, "negative fractional Amount floors before percent conversion");
    auto gold = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>(live, "50");
    check(gold->Apply(live.recipient, 0) && manager.GetUpgradeCost(&unit) == 55 &&
          gold->Remove(live.recipient, 0) && manager.GetUpgradeCost(&unit) == 110, "treasury feeds live gold quote");
}

void quotes() {
    Fixture f;
    auto& m = f.manager;
    auto& unit = f.old();
    check(m.GetUpgradeUnitType(nullptr) == -1 && m.GetUpgradeCost(nullptr) == 0 &&
          m.ResourceForUpgrade(nullptr) == -1, "no unit");
    check(m.GetUpgradeUnitType(&unit) == sword && m.GetUpgradeCost(&unit) == 110 &&
          m.ResourceForUpgrade(&unit) == 0 && m.GetUpgradeResourceCost(unit) == 20, "Warrior quote");
    f.grants.types[sword].upgrades = {34};
    check(m.GetUpgradeUnitType(&unit) == 34 && m.ResourceForUpgrade(&unit) == -1 &&
          m.GetUpgradeResourceCost(unit) == 0, "furthest upgrade has no resource");
    f.grants.types[sword].upgrades.clear();
    unit.veteran.discount = -3;
    check(unit.veteran.GetUpgradeDiscount() == -3, "signed unit discount");
    unit.ChangeUpgradeDiscount(2);
    check(unit.veteran.GetUpgradeDiscount() == 0, "clamp after adding to a loaded signed discount");
    unit.ChangeUpgradeDiscount(std::numeric_limits<Id>::max());
    unit.ChangeUpgradeDiscount(1);
    check(unit.veteran.GetUpgradeDiscount() == 0, "signed 32-bit wrap before clamp");
    unit.ChangeUpgradeDiscount(8);
    unit.ChangeUpgradeDiscount(-3);
    check(unit.veteran.GetUpgradeDiscount() == 5, "live discount for the quote");
    unit.military_formation = 1;
    check(m.GetUpgradeCost(&unit) == 210 && m.GetUpgradeResourceCost(unit) == 40, "corps");
    unit.levied = true;
    f.player.treasury.SetLeviedUnitUpgradeDiscountPercent(50);
    f.player.upgrade_cost_q8 = 100;
    check(m.GetUpgradeResourceCost(unit) == 13, "levy discount before truncated reduction");
    f.player.upgrade_cost_q8 = 256;
    check(m.GetUpgradeResourceCost(unit) == 1, "positive base minimum");
    f.defs[warrior].strategic_resource = 0;
    check(m.GetUpgradeResourceCost(unit) == 0, "same strategic resource");
    m.rules.levy_minimum = 3;
    f.player.upgrade_cost_q8 = 0;
    check(m.GetUpgradeResourceCost(unit) == 3, "levy floor applies to zero base");
    f.processor.players[0].valid = false;
    check(m.GetUpgradeUnitType(&unit) == -1 && m.GetUpgradeCost(&unit) == 0 &&
          m.GetUpgradeResourceCost(unit) == 0, "invalid player");
}

void legality() {
    Fixture f;
    auto& unit = f.old();
    auto& m = f.manager;
    auto& plot = f.cities.plots.at(f.map.GetPlotIndex(center));
    Territory& territory = m.territory;
    check(territory.GetDiplomaticTerritory(-1, &plot) == -1 &&
          territory.GetDiplomaticTerritory(0, nullptr) == -1 &&
          territory.GetDiplomaticTerritory(0, &plot) == 1, "invalid and owned");
    plot.owner = -1;
    check(territory.GetDiplomaticTerritory(0, &plot) == 2, "neutral");
    plot.owner = 2;
    check(territory.GetDiplomaticTerritory(0, &plot) == 3, "foreign");
    territory.allied = [](Id a, Id b) { return a == 0 && b == 2; };
    check(territory.GetDiplomaticTerritory(0, &plot) == 1, "allied");
    territory.allied = {};
    territory.suzerain = [](Id other) { return other == 2 ? 0 : -1; };
    check(territory.GetDiplomaticTerritory(0, &plot) == 1, "suzerain");
    territory.suzerain = {};
    f.resources.Stock()[0].reserved = 82;
    Details details;
    check(!m.CanUpgrade(nullptr, false) && !m.CanStart(nullptr, true), "null rejection");
    check(m.CanUpgrade(&unit, true, &details) && details.target == sword && details.failures.empty(),
          "visible despite gold, territory and resource shortage");
    check(!m.CanStart(&unit, false, &details) && details.required == 2 && details.resource == 0 &&
          details.failures == std::vector{Failure::gold, Failure::territory, Failure::resource},
          "all failures in native order");
    plot.owner = 0;
    f.player.treasury.SetGoldBalance(110 * 256 - 1);
    f.resources.Stock()[0].reserved = 80;
    check(!m.CanUpgrade(&unit, false), "fraction short of quote");
    f.player.treasury.SetGoldBalance(110 * 256);
    check(m.CanStart(&unit, false), "exact cost");
    f.resources.Stock()[0].reserved = 101;
    Details shortage;
    check(!m.CanUpgrade(&unit, false, &shortage) && shortage.required == 20, "no available resources");
    m.ignore_strategic = true;
    check(m.CanStart(&unit, false), "civilization level exemption");
    m.ignore_strategic = false;
    Simulation::Test::GrantAmountFixture live{f};
    auto exemption = Test::CreateAmount<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>(live, "true", "Ignore");
    check(exemption->Apply(live.recipient, 0), "apply levy exemption");
    check(!m.CanStart(&unit, false), "non-levied");
    unit.levied = true;
    check(m.CanStart(&unit, false), "levied exemption");
    check(exemption->Remove(live.recipient, 0) && !m.CanStart(&unit, false), "removing exemption restores stock check");
    unit.levied = false;
    auto& queue = f.cities.players.at(0).cities.at(first).queue;
    queue.SetIgnoreStrategicResourceRequirements(true);
    check(m.CanUpgrade(&unit, false), "city exemption");
    queue.SetIgnoreStrategicResourceRequirements(false);
    f.defs[sword].resource_cost.reset();
    check(m.CanUpgrade(&unit, false), "no XP2 row");
    f.defs[sword].resource_cost = 20;
    plot.purchased.reset();
    check(m.CanUpgrade(&unit, false), "no owning city");
    f.player.movement.units.at(old_id).remaining_q8 = 0;
    check(m.CanUpgrade(&unit, false) && !m.CanStart(&unit, true), "move gate before visible flag");
    unit.operations.location = init::invalid;
    check(!m.CanUpgrade(&unit, false), "no plot");
    f.config.slots[0].level = init::barbarian;
    check(!m.CanUpgrade(&unit, true), "barbarian hidden");
    check(f.player.units.size() == 2 && !unit.health.delayed_death &&
          f.resources.Stock()[0].amounts[0] == 100 && f.gameplay.calls == 601, "read-only validation");
}

void experience() {
    Fixture f;
    auto& xp = f.xp(f.old());
    std::vector<Id> levels;
    xp.report = [&](Hash event, Id value) {
        check(event == 0xa038d885 && xp.GetLevel() == value, "level stored before event");
        levels.push_back(value);
    };
    SetLevel(xp, 2);
    SetLevel(xp, 2);
    check(levels == std::vector<Id>{2, 2}, "unconditional level report");
    ResetCanPromote(xp, true);
    check(xp.can_promote && xp.at_threshold && !xp.notify_needed, "reset flags");
    xp.notify_needed = true;
    ResetCanPromote(xp, false);
    check(!xp.can_promote && !xp.at_threshold && xp.notify_needed, "notification independent");
    xp.ChangeAttackingExperienceModifier(25);
    xp.ChangeGeneralExperienceModifier(33);
    check(xp.general_q8 == 340 && xp.GetExperienceModifier(false, 50) == 468 &&
          xp.GetExperienceModifier(true, 50) == 532, "base 1.0, percent conversion and attack gate");
    xp.ChangeGeneralExperienceModifier(-33);
    check(xp.general_q8 == 255, "negative modifier floors");
}

void abilities() {
    Fixture f;
    auto& unit = f.old();
    auto& m = f.manager;
    auto& state = unit.veteran;
    m.abilities = {{true, true}, {false, false, true}, {true, false, false, {13}}};
    auto& civilian = f.player.units.at(first);
    check(m.CanHaveAbility(civilian, 0) && !m.CanHaveAbility(civilian, 1) &&
          m.CanHaveAbility(unit, 1) && !m.CanHaveAbility(unit, -1), "all and combat tags");
    check(!m.AddAbilityCount(unit, 2) && !m.ChangeAbilityCount(unit, 1, 0) &&
          !m.ChangeAbilityCount(unit, 3, 1), "unmatched tags and invalid changes");
    m.unit_tags[warrior] = {7, 13};
    check(m.CanHaveAbility(unit, 2), "any shared tag qualifies");
    std::vector<Id> calls;
    f.game.GetSignals().unit_ability_earned.Subscribe([&](const Unit* subject, Id index) {
        check(subject == &unit && state.HasAbility(index), "earned signal observes changed count");
        calls.push_back(10 + index);
    });
    f.game.GetSignals().unit_ability_revoked.Subscribe([&](const Unit* subject, Id index) {
        check(subject == &unit && !state.HasAbility(index), "revoked signal observes changed count");
        calls.push_back(-10 - index);
    });
    m.ability_report = [&](Unit&, Id index, bool added) { calls.push_back(added ? index : -index); };
    check(m.AddAbilityCount(unit, 2) && m.AddAbilityCount(unit, 1) &&
          m.ChangeAbilityCount(unit, 2, 3) && state.abilities[2] == 4, "multiple ability counts");
    check(state.GetAbilities() == std::vector<Id>{1, 2} && !state.HasAbility(-1) &&
          !state.HasAbility(3), "positive counts in index order");
    check(m.ChangeAbilityCount(unit, 2, -5) && state.abilities[2] == 0 &&
          calls == std::vector<Id>{12, 2, 11, 1, -12, -2}, "count clamp and callbacks");
    calls.clear();
    check(!m.RemoveAbilityCount(unit, -1) && m.RemoveAbilityCount(unit, 1) &&
          m.RemoveAbilityCount(unit, 1) && !state.HasAbility(1) &&
          calls == std::vector<Id>{-11, -1}, "one loss signal and report on last removal");
}

void setters() {
    Fixture f;
    auto& unit = f.old();
    auto& m = f.manager;
    auto& mover = f.player.movement.units.at(unit.id);
    std::vector<Event> events;
    m.notify = [&](Event event, Unit&) { events.push_back(event); };
    m.SetEmbarked(unit, true);
    m.SetEmbarked(unit, true);
    check(m.IsEmbarked(unit), "embarked");
    mover.activity = ops::intercept;
    check(!m.IsEmbarked(unit), "intercept masks embarkation");
    m.SetLevied(unit, true);
    m.SetLevied(unit, true);
    m.SetOriginalOwner(unit, 3);
    check(unit.levied && mover.original_owner == 3 &&
          events == std::vector{Event::embarked, Event::levied, Event::levied}, "setter signals");
}

void base_command() {
    Fixture f;
    auto& m = f.manager;
    auto& old = f.old();
    auto& movement = f.player.movement;
    f.player.treasury.SetGoldBalance(256000);
    f.xp(old).SetLevelAndExperience(2, 1);
    f.xp(old).SetVeteranName(4);
    old.build_charges = 3;
    old.levied = true;
    old.military_formation = 1;
    old.promotions = {7, 9};
    movement.units.at(old_id).activity = ops::sleep;
    movement.units.at(old_id).original_owner = 2;
    const auto parent = UnitLifetime::GetComponentID(f.player.units.at(first));
    f.lifetime.GetPairings().AddChild(parent, UnitLifetime::GetComponentID(old));
    m.abilities = {{true, true}, {false, true}, {true, true}, {true, false}};
    auto& state = old.veteran;
    f.xp(old).general_q8 = 257;
    state.abilities = {2, 1, 1, 1};
    std::vector<Event> events;
    std::vector<Id> earned;
    bool completed = false;
    m.notify = [&](Event event, Unit& unit) {
        events.push_back(event);
        if (event == Event::levied) {
            check(unit.levied, "levy event");
            old.promotions.insert(2);
        }
        if (event == Event::unit_signal) {
            check(unit.processed_turn && f.player.max_melee == 0, "signal before stats");
        }
    };
    m.base_start = [&](Unit& unit) {
        check(&unit == &old && events.back() == Event::upgraded, "base completion on old");
        completed = true;
    };
    f.grants.dispatch = [&](init::GrantStep step, Id, Unit* unit, Id) {
        if (step != init::GrantStep::game_unit) return;
        check(old.health.delayed_death && !old.operations.location.IsValid(), "kill before creation");
        f.costs.entries[sword].cost = 120;
        state.abilities.clear();
        unit->veteran.abilities = {0, 0, 2, 0};
        unit->promotions.insert(2);
        f.xp(*unit).promoted = [&](Id index) {
            old.promotions.erase(9);
            earned.push_back(index);
        };
        movement.units.at(old_id).embarked = true;
    };
    Unit* next = m.Start(old);
    check(next && completed && next->id == new_id && next->citizen_name == 4, "base replacement");
    check(f.player.treasury.GetGoldBalance() == 780 * 256 && f.resources.Stock()[0].amounts[0] == 100,
          "base command uses saved gold quote only");
    check(next->build_charges == 0 && next->military_formation == 1 &&
          f.player.max_melee == 45 && f.stats.GetNumUnitsConstructed(sword) == 0, "formation stats");
    check(earned == std::vector<Id>{2, 7, 9} && next->promotions == std::set<Id>{2, 7, 9},
          "late promotion scan then stable ordered grants");
    check(next->veteran.abilities == std::vector<Id>{1, 0, 2, 0} &&
          f.xp(*next).general_q8 == 258, "saved permanent abilities and modifier AsInt");
    const auto& mover = movement.units.at(new_id);
    check(mover.embarked && mover.activity == ops::sleep && mover.original_owner == 2,
          "late embarkation, original owner and saved activity");
    check(f.lifetime.GetPairings().GetParent(UnitLifetime::GetComponentID(*next)) == parent &&
          f.lifetime.GetPairings().GetParent(UnitLifetime::GetComponentID(old)) == UnitLifetime::empty,
          "parent transferred");
    check(events == std::vector{Event::command, Event::embarked, Event::levied, Event::processed,
                                Event::unit_signal, Event::upgraded}, "base order");
}

// Selected observations from native-small-unit-upgrade-1/action/unit-upgrade.jsonl.
void archived_command() {
    Fixture f;
    auto& m = f.manager;
    auto& unit = f.old();
    unit.health.SetDamage(25, f);
    auto& source = f.xp(unit);
    source.SetLevelAndExperience(2, 1);
    source.SetPromotion(7);
    check(source.GetExperienceForNextLevel() == 45 && !source.can_promote, "setup experience");
    f.player.treasury.SetGoldBalance(0);
    check(m.GetUpgradeUnitType(&unit) == 33 && m.GetUpgradeCost(&unit) == 110 &&
          !m.CanStart(&unit, false) && f.player.units.size() == 2, "zero-gold rejection");
    f.player.treasury.SetGoldBalance(256000);
    check(m.CanStart(&unit, false) && m.GetUpgradeResourceCost(unit) == 20, "funded quote");
    check(unit.type == 21 && f.grants.types[unit.type].hash == 0xe9b57b30 &&
          f.player.movement.units.at(old_id).formation == old_id, "Warrior identity");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 &&
          f.gameplay.resets == 0 && f.gameplay.sync == 1, "gameplay RNG before");
    namespace cmd = UnitCommands;
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.Initialize();
    commands.RegisterUpgrade();
    const auto slot = GameCore::Unit::Commands::Upgrade::GetCommandType(commands);
    check(slot == 15 && dynamic_cast<GameCore::Unit::Commands::Upgrade*>(commands.GetHandler(slot)) &&
          !dynamic_cast<GameCore::Unit::Commands::XP2::Upgrade*>(commands.GetHandler(slot)), "base upgrade registered");
    GameCore::City::Commands::Manager city_commands;
    GameCore::City::Operations::Manager city_operations(f.processor, 0);
    city_operations.Uninitialize();
    city_operations.Initialize(nullptr);
    const UnitOperations::Definitions rows({{ops::skip_hash}, {ops::move_to_hash}});
    UnitOperations::Registry registry(rows);
    registry.Initialize();
    bool checked = false;
    commands.factory = [&](Hash key, bool xp2) -> std::unique_ptr<GameCore::Unit::Commands::BaseHandler> {
        const auto* build = city_operations.GetHandler(0);
        check(key == cmd::upgrade && xp2 && city_commands.GetHandlerIDFromHash(CityCommand::purchase) == 0 &&
              city_commands.GetHash(7) == 0xd79111d4 && !city_commands.GetHandler(8) &&
              dynamic_cast<const GameCore::City::Operations::XP2::Build*>(build) &&
              build->hash == CityBuildOperation::hash && !city_operations.GetHandler(1) &&
              dynamic_cast<GameCore::Unit::Operations::SkipTurn*>(registry.GetHandler(0)) &&
              dynamic_cast<GameCore::Unit::Operations::MoveTo*>(registry.GetHandler(1)), "registries populated before XP2 upgrade");
        checked = true;
        return nullptr;
    };
    f.game.commands = &commands;
    f.game.city_commands = &city_commands;
    f.game.city_operations = &city_operations;
    f.game.operations = &registry;
    f.game.InitializeComponents();
    check(checked && dynamic_cast<GameCore::Unit::Commands::XP2::Upgrade*>(commands.GetHandler(slot)), "XP2 replaces original slot");
    ops::Context context{};
    context.unit_id = old_id;
    context.tactical_commands = true;
    GameCore::Unit::Operations::Manager operations{f.player.movement.units.at(old_id), unit.operations, nullptr, context, f};
    cmd::Actor actor{operations, unit};
    actor.upgrades = &m;
    GameCore::Unit::Commands::Request request;
    check(commands.MakeRequest(cmd::upgrade, {{{0x53777b05, 7}, {0x4a6c4a44, 4}}}, request) &&
          GameCore::Unit::Commands::Upgrade::EditParameters(request.parameters).target == PlotCoord{7, 4}, "shared location reader");
    check(GameCore::Unit::Commands::Upgrade::MakeRequests(commands, center, request) && request.runtime_id == 15 &&
          GameCore::Unit::Commands::Upgrade::EditParameters(request.parameters).target == center, "upgrade location");
    commands.Execute(actor, request);
    check(f.command_events.empty() && !unit.operations.IsDelayedDeath(), "inactive command suppressed");
    cmd::Values results;
    check(commands.CanStart(actor, request, true, &results) && results.scalars.at(0x3c0dec5b) == sword,
          "preview reports upgrade target");
    context.turn_active = true;
    results.scalars.clear();
    f.resources.Stock()[0].reserved = 81;
    check(!commands.CanStart(actor, request, false, &results) && results.scalars.at(0x3c0dec5b) == sword,
          "insufficient stock still reports target");
    f.resources.Stock()[0].reserved = 0;
    commands.Execute(actor, request);
    check(f.command_events == std::vector<Hash>{cmd::upgrade}, "local upgrade command event");
    Unit* next = &f.player.units.at(new_id);
    check(next && next->id == new_id && next->type == 33 && f.player.units.size() == 3 &&
          f.player.units.contains(first) && f.player.units.contains(old_id), "post-command IDs");
    const auto& xp = f.xp(*next);
    check(xp.level == 2 && xp.points == 1 && !xp.can_promote && !xp.at_threshold &&
          !xp.notify_needed && xp.HasPromotion(7) && source.HasPromotion(7), "Battlecry on both");
    check(f.player.treasury.GetGoldBalance() == 227840 &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u &&
          f.gameplay.resets == 0 && f.gameplay.sync == 1, "post-command gold and RNG");
    const auto& mover = f.player.movement.units.at(new_id);
    const auto& formation = f.player.movement.formations.at(new_id);
    check(f.grants.types[next->type].hash == 0x74833954 && mover.formation == new_id &&
          mover.activity == ops::awake && f.player.movement.formations.at(new_id).GetLocation() == center &&
          formation.remaining_q8 == 0 && formation.domain == 2 &&
          formation.members == std::vector<Hash>{new_id}, "Swordsman formation");
    // Additional state assertions from the call sequence.
    check(unit.health.delayed_death && unit.operations.IsDelayedDeath() &&
          !unit.operations.location.IsValid() && next->operations.location == center &&
          next->health.damage == 25 && next->processed_turn, "delayed kill and replacement");
    const auto& stack = f.grants.occupants.GetUnits(center);
    check(stack.size() == 1 && stack[0].GetID() == new_id && f.player.movement.units.at(new_id).remaining_q8 == 0,
          "map placement and exhaustion");
    check(f.resources.Stock()[0].amounts[0] == 80 && f.climate.consumed.empty() &&
          f.player.max_melee == 35, "iron payment and strength");
}

void xp2_payment() {
    Fixture f;
    auto& m = f.manager;
    auto& unit = f.old();
    f.player.treasury.SetGoldBalance(256000);
    f.climate.definitions[0] = {2, 3};
    f.xp(unit).can_promote = true;
    std::vector<Event> order;
    bool paid = false, completed = false;
    m.notify = [&](Event e, Unit&) {
        order.push_back(e);
        if (e == Event::processed) {
            f.costs.entries[sword].resource_cost = 12;
            f.costs.entries[sword].cost = 100;
        }
        if (e == Event::upgraded) {
            check(f.climate.co2_by_usage[3] == 36 && f.player.max_melee == 35, "climate then stats");
        }
    };
    f.training.resource_effects.amount_changed = [&](Id index, ResourceOwnership kind, Id amount) {
        check(index == 0 && kind == ResourceOwnership::Owned && amount == -12 &&
              f.player.max_melee == 0 && f.climate.consumed.empty(), "late resource quote");
        paid = true;
    };
    m.base_start = [&](Unit& old) {
        check(paid && order.back() == Event::upgraded && &old == &unit, "command completion");
        completed = true;
    };
    Unit* next = m.StartXP2(unit);
    check(next && completed && f.xp(*next).can_promote && f.xp(*next).at_threshold &&
          !f.xp(*next).notify_needed && f.player.treasury.GetGoldBalance() == 227840, "XP2 transfer");
    check(order == std::vector{Event::command, Event::levied, Event::processed, Event::upgraded},
          "XP2 omits game unit signal");
    for (int i = 0; i < 5; ++i) {
        Fixture other;
        auto& old = other.old();
        auto& queue = other.cities.players.at(0).cities.at(first).queue;
        other.player.treasury.SetGoldBalance(256000);
        if (i == 0) other.config.slots[0].level = Simulation::Religion::minor_level;
        if (i == 1) queue.SetIgnoreStrategicResourceRequirements(true);
        if (i == 2) {
            old.levied = true;
            other.manager.notify = [&](Event event, Unit&) {
                if (event == Event::processed)
                    other.game.players[0].ChangeIgnoreStrategicResourceLevied(1);
            };
        }
        if (i == 3) other.cities.plots.at(other.map.GetPlotIndex(center)).purchased.reset();
        if (i == 4) other.manager.ignore_strategic = true;
        check(other.manager.StartXP2(old) &&
              other.resources.Stock()[0].amounts[0] == (i == 4 ? 80 : 100), "XP2 payment gates");
    }
}

void operation() {
    Fixture f;
    auto& old = f.old();
    auto& m = f.manager;
    int lookups = 0;
    const GameCore::Unit::Operations::Upgrade::Resolver resolve = [&](Id owner) -> GameCore::Unit::Upgrade::Manager& {
        check(owner == 0, "upgrade owner");
        ++lookups;
        return m;
    };
    auto token = std::make_shared<int>(0);
    std::weak_ptr<int> lifetime = token;
    std::unique_ptr<GameCore::Unit::Operations::BaseHandler> owned =
        GameCore::Unit::Operations::Upgrade::Create([token, resolve](Id owner) -> auto& { return resolve(owner); });
    token.reset();
    check(!lifetime.expired(), "registered resolver owns capture");
    owned.reset();
    check(lifetime.expired() && !lookups, "virtual deletion releases resolver without lookup");
    const auto prototype = GameCore::Unit::Operations::Upgrade::Create(resolve);
    check(GameCore::Unit::Operations::Upgrade::GetOperationHash() == 0xd25fe9ae && prototype->GetHash() == 0xd25fe9ae &&
          prototype->GetType() == -1, "operation factory");
    const UnitOperations::Definitions rows({{ops::skip_hash}, {0xd25fe9ae}});
    UnitOperations::Registry registry(rows);
    registry.Initialize();
    check(GameCore::Unit::Operations::Upgrade::Register(registry, resolve) && registry.GetHandler(1) != prototype.get(),
          "direct operation registration");
    registry.Uninitialize();
    registry.Initialize();
    const UnitOperations::Worlds worlds{.upgrades = resolve};
    f.game.operations = &registry;
    f.game.operation_worlds = &worlds;
    f.game.InitializeComponents();
    ops::Context context{};
    context.owner = 0;
    context.unit_id = old_id;
    registry.Bind(context);
    check(GameCore::Unit::Operations::Upgrade::GetOperationType(context) == 1 && context.skip_id == 0 && !lookups,
          "definition order and deferred manager lookup");
    auto& handler = dynamic_cast<GameCore::Unit::Operations::Upgrade&>(*registry.GetHandler(1));
    GameCore::Unit::Operations::Manager actor{f.player.movement.units.at(old_id), old.operations, nullptr, context, f};
    const auto request = GameCore::Unit::Operations::Upgrade::MakeRequest(context);
    check(request.runtime_id == 1 && request.directive == -1 && !request.flags && !request.parameters &&
          !request.append && !request.from_user && !lookups, "upgrade request defaults");
    check(GameCore::Unit::Operations::Upgrade::MakeRequest({}).runtime_id == -1, "unregistered upgrade request");
    GameCore::Unit::Operations::Node node{request, 1, ops::awake, -1};
    check(!handler.CanStart(actor, node, {}, false) && !handler.CanStart(actor, node, center, true),
          "disabled operation");
    f.player.treasury.SetGoldBalance(256000);
    f.grants.types[sword].build_charges = 2;
    old.ChangeUpgradeDiscount(5);
    old.build_charges = 3;
    old.promotions = {7};
    f.xp(old).points = 15;
    f.xp(old).general_q8 = 512;
    m.abilities = {{.permanent = true, .all_units = true, .inactive = true}};
    m.AddAbilityCount(old, 0);
    f.grants.dispatch = [&](init::GrantStep step, Id, Unit*, Id) {
        if (step == init::GrantStep::game_unit) f.costs.entries[sword].cost = 100;
    };
    std::vector<Event> events;
    m.notify = [&](Event e, Unit&) { events.push_back(e); };
    ops::StartData data;
    handler.Start(actor, node, data);
    check(lookups == 1, "resolve a single acting player at start");
    auto& next = f.player.units.at(new_id);
    check(data.remove && data.action && next.build_charges == 5 && next.promotions.contains(7),
          "operation charges, promotions and completion");
    check(!f.xp(next).can_promote && !f.xp(next).at_threshold && f.xp(next).notify_needed &&
          f.xp(next).general_q8 == 256 && !next.veteran.HasAbility(0),
          "unconditional reset, no ability or modifier transfer");
    check(f.player.treasury.GetGoldBalance() == 875 * 256 &&
          f.resources.Stock()[0].amounts[0] == 100, "operation prices after creation");
    check(events == std::vector{Event::operation, Event::levied, Event::processed, Event::unit_signal,
                                Event::upgraded}, "operation order");
}

void promotion_draws() {
    Fixture f;
    f.player.treasury.SetGoldBalance(256000);
    f.classes[sword].random_choices = 1;
    f.pool.selections = {{2, 0}, {3, 0}};
    f.xp(f.old()).points = 15;
    auto* next = f.manager.StartXP2(f.old());
    check(next && f.xp(*next).can_promote && f.xp(*next).at_threshold &&
          f.xp(*next).notify_needed && f.pool.proposed == std::vector<ProposedPromotion>{{2, new_id}} &&
          f.gameplay.calls == 603 && f.gameplay.seed == 846759088, "random promotion choices");
    GameCore::Reporting::Notification::PromoteUnit notice;
    notice.AddPromotableUnit(UnitLifetime::GetComponentID(f.old()));
    notice.AddPromotableUnit(UnitLifetime::GetComponentID(*next));
    f.cities.find_promotion = [&](Id) { return &notice; };
    f.experience.erase(old_id);
    check(f.lifetime.DoDelayedDeath(f.old()) && !f.player.units.contains(old_id) &&
          notice.units.size() == 1 && notice.units[0].GetID() == new_id, "later promotion cleanup");
}

void failed_creation() {
    for (int handler = 0; handler < 3; ++handler) {
        Fixture f;
        auto& old = f.old();
        f.grants.types[warrior].upgrades.clear();
        f.player.treasury.SetGoldBalance(256000);
        // Bypass CanStart to exercise InitUnit returning null.
        if (handler == 0) check(!f.manager.Start(old), "base creation failure");
        if (handler == 1) check(!f.manager.StartXP2(old), "XP2 creation failure");
        if (handler == 2) {
            ops::Context context{};
            context.unit_id = old_id;
            GameCore::Unit::Operations::Manager actor{f.player.movement.units.at(old_id), old.operations, nullptr, context, f};
            ops::StartData data;
            GameCore::Unit::Operations::Upgrade{f.manager}.Start(actor, {}, data);
            check(data.action && data.remove, "operation completion on failure");
        }
        check(f.player.units.size() == 2 && old.health.delayed_death &&
              f.player.treasury.GetGoldBalance() == 256000, "delayed kill retained without payment");
    }
}

} // namespace

int main() {
    economic_spending(*std::make_unique<UpgradeTree>());
    economic_maintenance(*std::make_unique<UpgradeTree>());
    military_upgrade(*std::make_unique<UpgradeTree>());
    military_veterans(*std::make_unique<UpgradeTree>(), false);
    military_veterans(*std::make_unique<UpgradeTree>(), true);
    upgrade_tree(*std::make_unique<UpgradeTree>());
    creation_control(*std::make_unique<UpgradeTree>());
    creation_upgrade(*std::make_unique<UpgradeTree>(), true);
    creation_upgrade(*std::make_unique<UpgradeTree>(), false);
    upgrade_failed_view(*std::make_unique<UpgradeTree>());
    upgrade_dismissals(*std::make_unique<UpgradeTree>());
    upgrade_surplus(*std::make_unique<UpgradeTree>());
    registered_managers();
    lifecycle_and_discounts();
    prices();
    quotes();
    legality();
    experience();
    abilities();
    setters();
    base_command();
    archived_command();
    xp2_payment();
    operation();
    promotion_draws();
    failed_creation();
    {
        Fixture f;
        GameCore::Game::Instance game;
        f.manager.Initialize(&game);
        check(&f.manager.EditParent() == &game, "EditParent returns initialized parent game");
    }
}


// XP2 test 0x2c48b60 Manager::GetParent
