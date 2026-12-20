#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "Simulation/GameCommand.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "Simulation/Hotseat.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "Simulation/TurnEffects.hpp"
#include "Simulation/CityWorkers.hpp"
#include "Simulation/BarbarianUnitEnd.hpp"
#include "Simulation/CampLocation.hpp"
#include "Simulation/Hotseat/Units.hpp"
#include "Simulation/Hotseat/Scouts.hpp"

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameCore/Definition/ResearchCatalog.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace Simulation {
namespace {
using Id = std::int32_t;
using Hash = std::uint32_t;
namespace init = Initialization;
namespace orders = PlayerOperations;
namespace commands = CityCommandRequests;
namespace py = PlotYield;

void require(bool valid) {
    if (!valid) throw std::invalid_argument("invalid hotseat order");
}

template<class T>
T number(std::istream& fields) {
    std::string word;
    require(bool(fields >> word));
    T value{};
    const auto end = word.data() + word.size();
    auto result = std::from_chars(word.data(), end, value);
    require(result.ec == std::errc{} && result.ptr == end);
    return value;
}

void finish(std::istream& fields) {
    fields >> std::ws;
    require(fields.eof());
}

// Local scenario boundaries. No map generation, AI jobs, network,
// faith purchases, alliances, trade routes or disasters.
struct Services : init::Effects, Simulation::Movement::Reporter, Simulation::Religion::Effects, Simulation::Religion::FaithEffects,
                  World::Effects, TurnEffects, NotificationEffects {
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::logic_error("unexpected setup"); }
    void Send(Simulation::Movement::Event) override {}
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

    void Run(World::Step) override {}
    Hash MapComponentCount() const override { return 0; }
    void MapComponentTurn(Hash) override {}
    void CheckGuarantees(Id, Id) override {}
    std::optional<Id> PercentVolcanoesActive(Id) const override { return {}; }
    void ReportVolcano(Id, bool) override {}
    bool IsRevealed(Id, Id) const override { return false; }
    void NotifyVolcano(Id, Id, Hash) override {}
    void CompilePossibleEvents(Id, World::EventChoices&) override {}
    void LogPossibleEvents(Id) override {}
    void ApplyEvent(const World::PossibleEvent&) override {}
    Id DiplomaticFavorPerTurnQ8(Id, bool) const override { return 0; }
    void ChangeDiplomaticFavor(Id, Id, Id) override {}
    bool HasDiscussions() const override { return false; }

    void BeginPlayerTurn(Id) override { throw std::logic_error("unbound player"); }
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id, bool) override { throw std::logic_error("unbound player"); }
    void DoTurn(Id) override { throw std::logic_error("unbound player"); }
    void DoInactiveAITurn(Id) override {}
    void Added(Id, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(Id, const GameCore::Reporting::Notification::Instance&, bool) override {}
    void Dismissed(Id, const GameCore::Reporting::Notification::Instance&) override {}
    void LocalBlockingChanged(Id, Id) override {}
    Id EndTurnBlockingState(Id, bool) override { throw std::logic_error("unbound player decisions"); }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override { throw std::logic_error("unbound queues"); }
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override { throw std::logic_error("unbound player"); }
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override { throw std::logic_error("unbound player"); }
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

struct CampUnitRules {
    Id defender_tech, interval;
};

struct CampRules {
    Id terrain, handicap;
    std::optional<CampUnitRules> units{};
};

constexpr Id monument = 0, palace = 1, granary = 2;
constexpr Hash building_hashes[]{0x874bf3a0u, 0x9010, 0xd26a83b4u};
constexpr AutoDecision decisions[]{{DecisionType::ChooseCityProduction, 3, false},
                                   {DecisionType::ChooseTech, 3, false},
                                   {DecisionType::ChooseCivic, 3, false},
                                   {DecisionType::ConsiderGovernmentChange, 3, false},
                                   {DecisionType::FillCivicSlot, 3, false}};

// Resolved starter rows for this two-civic scenario. Both owners use the
// diplomatic-to-wildcard replacement from the archived government fixture.
constexpr Id chiefdom = 0, autocracy = 1, god_king = 2, urban_planning = 3;
const GameCore::Definition::Government influence_rows[]{{1, 100, 1}, {3, 100, 1}};

Id required_id(const auto& rows, std::string_view name) {
    const auto row = std::ranges::find_if(rows, [&](const auto& r) { return r.type_name == name; });
    require(row != rows.end());
    return static_cast<Id>(row - rows.begin());
}

Policies::Rules starter_policies(Id laws, Id philosophy) {
    Policies::Rules rules;
    rules.allows_any = {false, false, false, false, true};
    rules.policies = {{.type = 1, .civic = laws, .hash = 1795855951},
                      {.type = 1, .civic = laws, .hash = 2441458279u},
                      {.type = 0, .civic = laws, .hash = 2527634200u},
                      {.type = 0, .civic = laws, .hash = 1036612372}};
    rules.governments = {{.slots = {{1, 1}, {0, 1}}, .hash = 1855162266},
                         {.slots = {{1, 1}, {0, 1}, {2, 1}, {4, 1}}, .civic = philosophy,
                          .tier = 0, .hash = 1163285806}};
    // Scale the price to the short graph and the starting Palace income.
    rules.unlock.speed = GameCore::Definition::GameSpeed{25, 5, 5};
    rules.unlock.escalation = 100;
    return rules;
}
} // namespace

struct GameSession::Hotseat final : Services, orders::Effects {
    const GameCore::Game::GlobalParameters* parameters = nullptr;
    GameCore::Phase::Processor turns;
    Messages::Manager messages;
    GameCore::Exports::Context context{messages, turns, *this};
    WorldTurnManager round;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Configuration::Game::Instance config;
    init::Initializer game;
    Messages::PauseState pause;
    Deals::Context deal_context;
    GameCore::Diplomacy::Deal::Manager deals{deal_context};
    init::GameStream stream{game, *this, pause, deals};
    // The immutable catalog must outlive the factory's prepared statements.
    std::optional<Rules::Catalog> gameplayCatalog;
    GameCore::Context::Instance definitions{stream};

    // Current game and definition accessors in XP2 are process-wide. Scope
    // these bindings to one synchronous call, including nested sessions.
    struct ActiveGame : private GameCore::Context::Globals {
        GameCore::Context::Instance* previousContext = ms_pkCurrentContext;
        GameCore::Game::Instance* previousGame = ms_pkCurrentGame;
        GameCore::Configuration::Game::Instance* previousConfig = ms_pkConfiguration;
        const GameCore::Game::GlobalParameters* previousParameters = ms_pkParameters;

        ActiveGame(Hotseat& host, GameCore::Game::Instance& source) {
            ms_pkCurrentContext = &host.definitions;
            ms_pkCurrentGame = &source;
            ms_pkConfiguration = &host.config;
            ms_pkParameters = &source.parameters;
        }
        ~ActiveGame() {
            ms_pkParameters = previousParameters;
            ms_pkConfiguration = previousConfig;
            ms_pkCurrentGame = previousGame;
            ms_pkCurrentContext = previousContext;
        }
    };
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    Id pottery = 0, mining = 0;
    Policies::Rules policies;
    CivicsCommands::World policy_world{turns, *this};
    init::StartingGrants grants{game, techs, civics, policies, round.religion, *this, *this};
    GameCore::Game::Religion faith{map, *this};
    GameCore::City::Placement cities{grants, faith};
    CityTransfer::World owners{cities};
    commands::World command_world{owners};
    commands::Cache command_cache{command_world, {grants, building_hashes},
        [this](Id id) { return turns.players.at(id).IsTurnActive(); },
        [this](const auto& message) { context.BroadcastMessage(message); }};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields terrain{map, defs};
    GameCore::Map::Improvement::Builder improvements{cities, terrain};
    Wonders::World land{improvements};
    std::optional<GameCore::Map::Instance> liveMap;
    GameCore::Map::Player::Visibility::Manager* sight = nullptr;
    const ZoningDefinition districts[1]{{.type = "DISTRICT_CITY_CENTER", .hash = py::city_center,
        .requires_placement = false, .internal = true, .hit_points = 200, .city_center = true}};
    DistrictConstruction::World sites{land, districts};
    GameCore::Trade::Manager routes{map};
    YieldMonitor::Context yields{{terrain, routes, turns}};
    GameCore::Player::Operations::Manager registry;
    GameCore::XP2::Reporting::Notification::Manager notices;

    struct Player {
        CityTransfer::Player view;
        CityTransfer::Roster roster{view};
        init::GrantPlayer& state = roster.grants;
        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Economic{100}, {}};
        PlayerUpkeep upkeep;
        PlayerCities completion;
        PlayerBuildingProduction construction;
        init::DistrictManager districts;
        orders::Manager operations;
        orders::Unlock unlock{0, false, &state.treasury, [](Id) {}};
        Policies::Context policy_context;
        CivicsCommands::Player policy_commands{policy_context, state.policies};
        PolicyDecision policy_decision{state.policies, policy_context};
        TurnNotifications pending;
        CityDecision decision{};
        GameCore::Player::ComponentID target{};
        py::Player plots;
        Score::Player empire{.id = view.owner, .major = completion.owner.major,
                             .game_culture = &upkeep.civic_rules, .culture = &state.culture, .techs = &state.techs};
        GameCore::Player::Scoring scoring{empire};

        struct Statistics {
            GameCore::Player::Congress congress;
            GameCore::Player::Stats stats;
            Statistics(GameCore::Player::Instance& owner, init::GrantPlayer& state, Score::Player& score)
                : stats(GameCore::Player::Stats::Construct(state, congress)) {
                congress.Initialize(owner);
                stats.score = &score;
                stats.Initialize(state, false);
                state.statistics = &stats;
            }
            ~Statistics() {
                stats.player->statistics = nullptr;
                stats.Uninitialize();
                congress.Uninitialize();
            }
        };
        std::optional<Statistics> statistics;

        Player(Hotseat& h, Id id)
            : view{h.owners, id},
              upkeep{h.techs, state.techs, state.treasury, h.civics, state.culture, influence, resources},
              completion{h.turns.players[id], {}},
              operations{h.registry, h, id, false, false, completion.owner.human, false},
              policy_context{h.policies, h.civics, state.culture, h.techs, state.techs, h.turns.turn},
              pending{h.notices, h} {
            districts.definitions = h.districts;
            const init::DistrictTraits::Row rows[1]{};
            districts.Initialize(h.game.players.at(id), {.civilization = std::span<const Id>{}, .rows = rows},
                                 h.defs.features.size());
            h.notifications[id] = &pending;
            pending.decisions.policies = &policy_decision;
            pending.update.configured_human = completion.owner.human;
            pending.update.automatic = decisions;
            pending.update.create = [this](const AutoDecision& definition, const PlayerDecisions& owner) {
                auto record = pending.manager.Create(definition, owner, pending.update);
                // As in Send(type, component), set the target after the production
                // creator and before the manager checks expiry or duplicates.
                if (record && definition.kind == DecisionType::ChooseCityProduction)
                    record->target = target;
                return record;
            };
            h.managers[id] = &roster.manager;
            roster.manager.upkeep = &upkeep;
            roster.manager.completion_cities = &completion;
            roster.run = [this, &h](ActivationStep step) {
                if (step != ActivationStep::begin_signal) return;
                policy_context.turn = h.turns.turn;
                if (roster.manager.IsBarbarian()) h.barbarians.current_turn = h.turns.turn;
            };
            upkeep.research_effects = state.research_effects;
            upkeep.scoring = &scoring;
            upkeep.influence_context.owner = {id, true, Influence::CivilizationLevel{completion.owner.major, false}};
            upkeep.faith.emplace(state.religion, h.faith,
                Simulation::Religion::FaithInputs{h.round.religion, completion.owner.human}, h);
            operations.technologies.emplace(h.techs, state.techs);
            operations.culture.emplace(h.civics, state.culture);
            h.terrain.players.slots[id] = {id, &plots};
        }
    };
    std::map<Id, Player> players;

    struct Npc {
        NpcPlayer player;
        GameCore::AI::Control::Manager control;
        GameCore::AI::CityManager& cities;
        std::vector<WorkerPlot> workers;

        Npc(Hotseat& h, Id id)
            : player{id, h.terrain, h.npc_units}, cities{*h.game.players.at(id).GetCityManager()} {
            player.live = &h.game.players.at(id);
            player.live->ai_control = &control;
            // Control clears its turn listeners before the city and NPC managers subscribe.
            if (!player.live->player_signals) player.live->player_signals = std::make_unique<GameCore::Player::Signals>();
            control.Initialize(player.live);
            cities.Initialize(player.live);
            control.run = [&h](GameCore::AI::Control::Manager::Step step) {
                using enum GameCore::AI::Control::Manager::Step;
                if (step == process_ai) h.global_ai.ProcessAi();
                else if (step == end_processing) h.global_ai.EndAiProcessing();
                else if (step == wait) h.global_ai.WaitForJobs();
            };
        }
    };
    std::optional<GameCore::Unit::Manager> lifetime;
    std::optional<GameCore::Unit::Sight::Manager> unit_sight;
    std::vector<NpcUnitDefinition> npc_units;
    NpcGame npc_game;
    std::optional<NpcKnowledge> knowledge;
    std::optional<Npc> free_owner, barbarian_owner;
    std::optional<BarbarianUnitEnd> barbarian_end;
    GameCore::FreeCities::Manager free_cities;
    GameCore::Barbarian::Manager barbarians;
    std::optional<HotseatScouts> scouts;

    struct Capital {
        Hotseat& host;
        GameCore::City::Instance& city;
        Id center;
        GameCore::City::Districts districts;
        DistrictConstruction::Construction placement{host.sites, city};
        std::vector<WorkerPlot> plots = std::vector<WorkerPlot>(FoundCity::CityHexspace::GetNumPlots());
        GameCore::Definition::Building_XP2 growth[3]{};
        static constexpr ImprovementHousingRule housing[]{{1, 2}, {0, 0}};
        GrowthPlots area{city, host.terrain, host.cities.plots, housing};
        Score::BuildingDefinition buildings[3]{};
        Score::CityView view{city.city, city.buildings};
        BuildingWork work{.center = center};
        BuildingCompletion completion{city.buildings, 0, nullptr, 0, Economic{100}, {}, {}, &work};
        BuildingCompletion completions[3]{completion, completion, completion};
        CityPurchase purchase;
        BuildingDefinition rows[3]{};
        BuildingProduction production{rows};
        BorderExpansion border = host.cities.CultureBorders(city);
        PopulationEffects population{city.citizens, {.city = city.key, .plots = plots}};
        GameCore::City::Operations::Manager builds{host.turns, city.key.owner};
        CityOperations::Codec codec{builds, host.map, {building_hashes}};
        CityOperations::Cache cache{builds, host.map, city.queue};
        const CityYields* rates[1]{};
        Simulation::Religion::FaithCity faith_city{.id = city.key.id, .record = &city};

        Capital(Hotseat&, Player&, GameCore::City::Instance&, const City&, Id plot);
        WorkerInputs workers();
        CityTurnInputs inputs(ActivationCity&);
    };
    std::map<Id, Capital> capitals;
    std::optional<HotseatUnits> units;
    Modifiers::Events::Objects objects{cities, terrain, {}};
    Modifiers::Collections::Roster subjects;
    std::array<Modifiers::Collections::Player, 2> yield_players{};
    std::array<Modifiers::Collections::City, 2> yield_cities{};
    std::optional<GameEffects::Instance> policy_effects;
    std::optional<Modifiers::Events::GameplayEvents> events;

    Hotseat(GameCore::Game::Instance&, Hash first, Hash second, const std::string& catalog,
            std::optional<CampRules> camps);
    std::span<const Id> AliveMajors() const override { return game.lists.majors; }
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete message) override { context.BroadcastMessage(message); }
    void ReportOperation(Id, Hash) override {}
    void refresh_decisions(Id id);
    void ReportTurn(TurnReport report) override {
        if (report.type == TurnReport::Type::activated) refresh_decisions(report.player);
    }
    void UpdateEndTurnBlockingState(Id id) override {
        refresh_decisions(id);
        turns.UpdateEndTurnBlockingState(id, *this);
    }
    void prepare_camp_units(CampUnitRules);
    void bind_npcs(const GameCore::Game::GlobalParameters&, Id handicap);
    orders::Manager& operations(Id);
    void submit(Id, orders::Operation, const orders::Parameters&);
    void choose(Id, bool science, Id index);
    void bind_policy_yields();
    void bind_government(Id);
    void policy_effect(Id, Policies::Signal, Id);
    CivicsCommands::Cache policy_cache(Id);
    void change_policy(Id, std::string_view command, Hash value, Id slot);
    void inspect_policies(Id, std::ostream&);
    void build(Id, Hash city, Hash building);
    void city_order(Id, Hash city, Hash command, const commands::Arguments&);
    void show_plots(Id, std::ostream&) const;
    void end(Id, Hash reason);
    void step();
    void status(std::ostream&) const;
};

WorkerInputs GameSession::Hotseat::Capital::workers() {
    for (std::size_t i = 0; i < plots.size(); ++i) {
        const auto& tile = host.cities.plots.at(city.plot_state.plots[i]);
        plots[i].owner = tile.owner;
        plots[i].improvement = tile.improvement;
        plots[i].improvement_owner = tile.improvement_owner;
        plots[i].working_city_matches = tile.working == city.key;
    }
    return population.workers;
}

GameSession::Hotseat::Capital::Capital(Hotseat& h, Player& owner, GameCore::City::Instance& record,
                                       const City& start, Id plot)
    : host(h), city(record), center(plot), districts{owner.districts, host.terrain, {}, center},
      purchase{city.queue, city.key.id, owner.state.treasury, owner.state.religion, owner.upkeep.faith->inputs, h} {
    city.SetComponentID(city.key.owner, city.key.id);
    city.city.population = start.population;
    city.city.growth.food_q8 = start.growth.GetFood();
    city.identity.location = city.view.location = host.map.GetPlotXY(center);
    city.identity.original_owner = city.key.owner;
    city.identity.capital = city.original_capital = true;
    city.faith.entries = {{GameCore::ReligionTypes(-1), start.population, GameCore::FixedPoint(start.population * 50), true}};
    city.plot_state.center = center;
    city.gold.Initialize(city, {0, 3, h.defs.districts.size(), h.defs.terrains.size()});
    purchase.gold = &city.gold;
    purchase.territory = &host.cities;
    purchase.center = center;
    purchase.plot_purchase_enabled = true;
    host.cities.plots[center].terrain = host.terrain.plots[center].terrain = 0;
    for (Id index : {center, center - 1, center + 1}) {
        const auto at = host.map.GetPlotXY(index);
        host.cities.SetPurchasedByCity(at, city.key.owner, city.key.id);
        host.cities.SetWorkingCity(at, city.key.owner, city.key.id);
    }
    for (Id i = 0; i < static_cast<Id>(plots.size()); ++i) {
        const auto* plot = FoundCity::CityHexspace::GetPlotFromCityIndex(host.map, city, i);
        if (!plot) throw std::logic_error("capital requires a full three-ring neighborhood");
        city.plot_state.plots.push_back(plot->index);
        plots[i].location = plot->location;
    }
    city.buildings.Initialize(city, 3);
    city.queue.Reset({3, 0, host.sites.definitions.size(), 0, 0});
    placement.Bind(districts);
    host.terrain.cities.push_back(city.plot_state);
    // Only the center placement sequence of Placement::Set (0x28bd1c0).
    // The scenario supplies the population, starting buildings and worked land.
    const auto* tile = city.GetPlot(host.map);
    if (!host.sites.SetDistrictType(tile, host.cities.center_district, city.GetOwner()))
        throw std::logic_error("cannot place capital center");
    auto* district = host.sites.EditDistrictAt(city.GetLocation());
    if (!district || district != city.GetDistrict()) throw std::logic_error("missing capital district");
    host.cities.plots[center].city = city.center_complete = true;
    host.sites.SetComplete(district, true, true);
    city.queue.SetDistrictPlacement(*district, district->GetLocation(host.map));
    host.cities.SetValidDomains(*tile);
    city.buildings.SetBuildingLocation(palace, center);
    city.buildings.SetEraCreatedToGameEra(palace, 0);
    growth[palace] = {1, 2, false};
    growth[granary] = {2, 0, false};
    city.growth.buildings = growth;
    city.growth.housing.fresh_water = true;
    rows[monument].rules.cost = 60;
    rows[granary].rules.cost = 65;
    for (Id i = 0; i < 3; ++i) {
        completions[i].definition_cost = rows[i].rules.cost;
        rows[i].completion = &completions[i];
        rows[i].rules.type_hash = building_hashes[i];
    }
    rows[granary].technology = h.pottery;
    rows[palace].capital = true;
    owner.construction.SetCanEverConstruct(rows, {.civilization = std::span<const Id>{}});
    production.player = &owner.construction;
    production.city = &city;
    production.game = &host.cities;
    city.queue.effects.buildings = &production;
    city.citizens.Initialize(city, h.defs.yields.size());
    population.workers.yields = city.citizens.focus;
    auto& yields = city.yields.emplace(city.city, city.citizens, city.queue, h.terrain, city.plot_state);
    city.resources.Initialize(city, host.cities.plots);
    const auto& types = h.defs.types;
    yields.buildings.resize(3);
    yields.buildings[palace].changes = {{types.production, 2}, {types.culture, 1},
                                       {types.gold, 5}, {types.science, 2}};
    yields.buildings[granary].changes = {{types.food, 1}};
    yields.buildings[monument].changes = {{types.culture, 2}};
    yields.capital = city.IsCapital();
    yields.gold = &city.gold;
    yields.religion = &city.faith;
    yields.effects[types.faith].extra_per_population_q8 = 128;
    rates[0] = city.gold.rates = faith_city.rates = &yields;
    population.workers.yield_rules = &host.terrain;
    population.workers.food_surplus_q8 = [this] {
        return GameCore::City::Growth::GetFoodSurplus(city.city, city.yields->GetYield(host.defs.types.food),
                                          completion.economic);
    };
    population.faith = &city.faith;
    population.religions = &host.faith;
    city.citizens.DoFoundCity(city.city, workers());

    border.capability = true;
    border.can_annex = true;
    border.first_cost = h.parameters ? h.parameters->CULTURE_COST_FIRST_PLOT() : 10;
    border.later_multiplier = h.parameters ? h.parameters->CULTURE_COST_LATER_PLOT_MULTIPLIER() : 3;
    border.later_exponent = h.parameters ? h.parameters->CULTURE_COST_LATER_PLOT_EXPONENT() : 1.5f;

    auto& u = owner.upkeep;
    owner.empire.cities = {&view, 1};
    owner.empire.building_definitions = buildings;
    u.science.cities = rates;
    u.culture_turn.yield.cities = rates;
    u.gold.cities = {&city.gold, 1};
    u.faith->inputs.cities = {&faith_city, 1};
    u.influence_context.cities = 1;
    owner.completion.queues = owner.construction.cities;
    owner.roster.city_inputs = [this](auto& active, ActivationCity& activation) {
        if (&active != &city) throw std::logic_error("unexpected city in capital roster");
        return inputs(activation);
    };
    cache.find = [this](Hash key) { return key == city.key.id ? &city.queue : nullptr; };
    cache.broadcast = [this](const auto& message) { host.context.BroadcastMessage(message, codec); };
    cache.update_blocking = [this](Id id) { host.UpdateEndTurnBlockingState(id); };
}

CityTurnInputs GameSession::Hotseat::Capital::inputs(ActivationCity& activation) {
    const auto index = city.queue.GetCurrentProductionBuilding();
    CityTurnInputs result{index == -1 ? completion : completions[index], border, {}, {}};
    if (index != -1)
        result.production = rows[index].rules;
    result.defenses.districts = city.GetDistricts().GetList();
    result.defenses.find_district = [this](Hash id) {
        auto* district = city.EditDistricts().EditDistrictByID(id);
        return district ? district->GetCombat() : nullptr;
    };
    result.growth = city.growth;
    result.yields = &*city.yields;
    result.identity.emplace(city.identity, host.owners.pressure, activation);
    result.population = &population;
    return result;
}

GameSession::Hotseat::Hotseat(GameCore::Game::Instance& source, Hash first, Hash second, const std::string& catalog,
                              std::optional<CampRules> camps)
    : round{source.EditSyncRandom(), *this}, game{config, turns, source.gameplay, source.map, *this, &map} {
    definitions.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    ActiveGame active(*this, source);
    world = &round;
    notices.Initialize(game.components);
    game.grants = &grants;
    game.messages = &messages;
    game.InitializePlayerManager();
    autoplay_effects.config = &config;
    if (catalog.empty()) {
        policies = starter_policies(0, 1);
        techs.definitions = {{5}, {8}};
        techs.nodes = {{GameCore::TechTypes{0}, true, -1}, {GameCore::TechTypes{1}, true, -1}};
        techs.nodes[1].AddPrereq(GameCore::TechTypes{0});
        techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
        civics.definitions = {{3}, {7}};
        civics.nodes = {{GameCore::CivicTypes{0}, true, -1}, {GameCore::CivicTypes{1}, true, -1}};
        civics.nodes[1].AddPrereq(GameCore::CivicTypes{0});
        civics.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
    } else {
        Research::LoadResearchCatalog(catalog, techs, civics);
        pottery = required_id(techs.definitions, "TECH_POTTERY");
        mining = required_id(techs.definitions, "TECH_MINING");
        const auto laws = required_id(civics.definitions, "CIVIC_CODE_OF_LAWS");
        policies = starter_policies(laws, required_id(civics.definitions, "CIVIC_POLITICAL_PHILOSOPHY"));
        techs.current_era = techs.definitions[pottery].era;
        civics.current_era = civics.definitions[laws].era;
        const auto& db = gameplayCatalog.emplace(catalog);
        // Load these before GlobalAi reads the collection indices. The
        // scenario supplies its own unit roster and grant IDs.
        using namespace GameCore::Definition;
        auto connection = db.connection();
        DefinitionCollectionBuilder builder(connection.get());
        auto& repo = *definitions.m_pkDefinitions;
        builder.BuildCollection<AiEventCollectionBuilder>(
            const_cast<AiEventCollection&>(repo.GetAiEventDefinitions()));
        builder.BuildCollection<AiScoutUseCollectionBuilder>(
            const_cast<AiScoutUseCollection&>(repo.GetAiScoutUseDefinitions()));
        builder.BuildCollection<AllowedMoveCollectionBuilder>(
            const_cast<AllowedMoveCollection&>(repo.GetAllowedMoveDefinitions()));
        builder.BuildCollection<PlotEvalConditionCollectionBuilder>(
            const_cast<PlotEvalConditionCollection&>(repo.GetPlotEvalConditionDefinitions()));
        builder.BuildCollection<PseudoYieldCollectionBuilder>(
            const_cast<PseudoYieldCollection&>(repo.GetPseudoYieldDefinitions()));
        builder.BuildCollection<RouteCollectionBuilder>(
            const_cast<RouteCollection&>(repo.GetRouteDefinitions()));
        builder.BuildCollection<SettlementPreferenceCollectionBuilder>(
            const_cast<SettlementPreferenceCollection&>(repo.GetSettlementPreferenceDefinitions()));
        builder.BuildCollection<TargetTypeCollectionBuilder>(
            const_cast<TargetTypeCollection&>(repo.GetTargetTypeDefinitions()));
        source.parameters.Initialize(&db);
        parameters = &source.GetParameters();
        civics.InitializeNewGame(source.gameplay);
        techs.InitializeNewGame(source.gameplay);
    }
    defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
    // Match this scenario's plot yield indices even with a supplied research catalog.
    auto& yield_rows = const_cast<GameCore::Definition::YieldCollection&>(definitions.m_pkDefinitions->GetYieldDefinitions());
    for (const char* name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetYieldType(name);
        row->SetCollectionIndex(yield_rows.GetCount());
        yield_rows.push_back(std::move(row));
    }
    for (auto hash : {111u, 112u, 113u}) defs.terrains.emplace_back().hash = hash;
    defs.terrain_changes = {{111, {py::food, 1}}, {112, {py::food, 2}}, {112, {py::production, 1}},
                            {113, {py::food, 2}}, {113, {py::production, 1}}};
    cities.center_district = 0;
    defs.districts = {{districts[cities.center_district].hash, districts[cities.center_district].internal}};
    defs.improvements = {{GameCore::Utilities::MakeHash("IMPROVEMENT_FARM"), {{defs.types.food, 1}}},
                         {GameCore::Utilities::MakeHash("IMPROVEMENT_MINE"), {{defs.types.production, 1}}}};
    if (camps) {
        const auto hash = GameCore::Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP");
        defs.improvements.push_back({hash});
        auto& builder = improvements;
        builder.definitions.resize(defs.improvements.size());
        auto& camp = builder.definitions.back();
        camp.improvement_type_hash = hash;
        camp.camp = true;
        camp.terrains = {{camps->terrain}};
        for (auto& tile : builder.tiles) tile.area = 0;
        builder.areas[0].counts.resize(builder.definitions.size());
        game.GetSignals().build = &builder;
    }
    cities.plots.resize(map.GetPlotCount());
    for (Hash i = 0; i < map.GetPlotCount(); ++i)
        cities.plots[i].terrain = terrain.plots[i].terrain = 1;
    cities.BindPlotYields(terrain);
    if (parameters) {
        cities.plot_influence = {
            parameters->PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE(), parameters->PLOT_INFLUENCE_DISTANCE_MULTIPLIER(),
            parameters->PLOT_INFLUENCE_RING_COST(), parameters->PLOT_INFLUENCE_WATER_COST(),
            parameters->PLOT_INFLUENCE_IMPROVEMENT_COST(), parameters->PLOT_INFLUENCE_RESOURCE_COST(),
            parameters->PLOT_INFLUENCE_NW_COST(), parameters->PLOT_INFLUENCE_YIELD_POINT_COST()};
    } else {
        cities.plot_influence = {3, 10, 12, 6, -3, -5, -7, -1};
    }
    cities.workers = [this](GameCore::City::Instance& record) {
        const auto owner = record.GetOwner();
        if (game.IsFreeCities(owner)) return CityWorkers(cities, record, free_owner->workers);
        return capitals.at(owner).workers();
    };
    registry.Initialize();
    if (camps) {
        game.visibility = sight = &liveMap.emplace(map, land).EditPlayerVisibility();
        sight->Initialize(map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
        if (camps->units) prepare_camp_units(*camps->units);
    }
    for (auto id : {0, 1, 62, 63}) {
        const bool human = id < 2;
        auto& slot = config.slots[id];
        slot.level = human ? init::major : id == 62 ? init::free_cities : init::barbarian;
        slot.SetTeam(id);
        if (human) slot.SetAsHuman();
        else slot.SetAsAI();
        auto& instance = *game.AllocateInstance(id);
        game.InitializeAliveState(id, true);
        turns.players[id].human = slot.IsHuman();
        turns.players[id].major = slot.IsMajor();
        instance.ever_alive = instance.in_use = true;
        if (sight) {
            // Match ManagerInitializePlayer before capital ownership changes sight.
            game.InitializeLists();
            sight->InitializePlayer(id);
        }
        auto& owner = players.try_emplace(id, *this, id).first->second;
        if (!npc_units.empty()) owner.statistics.emplace(instance, owner.state, owner.empire);
        if (human) {
            const auto key = id ? second : first;
            instance.city_order.push_back(static_cast<Id>(key));
            auto& list = cities.players.at(id);
            list.production = &owner.construction;
            auto* city = list.CreateAt(key, owner.state.religion);
            capitals.try_emplace(id, *this, owner, *city, source.cities.at(key), id ? 524 : 502);
        }
    }
    bind_policy_yields();
    for (auto id : {0, 1}) bind_government(id);
    game.InitializeLists();
    bind_npcs(source.GetParameters(), camps ? camps->handicap : -1);
    owners.RefreshViews();
    messages.Initialize();
    messages.BindTurns(turns, *this);
    YieldMonitor::EditInstance(yields).Initialize();
    messages.signal = [this](Hash event) { yields.Send(event); };
    routes.effects.started = [this](const GameCore::Trade::Route& route) {
        yields.Send(0x5d706996, {0, route.origin, route.destination});
    };
    routes.effects.ended = [this](const GameCore::Trade::Route& route, bool) {
        yields.Send(0x5d706996, {0, route.origin, route.destination});
    };
    owners.effects.update_blocking = [this](Id id) { UpdateEndTurnBlockingState(id); };
    command_world.purchase = [this](GameCore::City::Instance& record) -> const CityPurchase* {
        const auto it = capitals.find(record.key.owner);
        return it != capitals.end() && &it->second.city == &record ? &it->second.purchase : nullptr;
    };
    messages.BindCityCommands(command_world);
    CivicsCommands::Bind(messages, policy_world);
    messages.BindPlayerOperations([this](Id id) {
        return players.contains(id) ? &operations(id) : nullptr;
    });
    messages.BindMessage<GameCore::Messages::CityOperation>(0x7ce9adc2, capitals.at(0).codec,
        [this](const auto& order) {
            if (auto it = capitals.find(order.owner); it != capitals.end()) order.Execute(it->second.cache);
        });
    context.broadcast = [this](std::string_view bytes) { context.QueueMessage(turns.local_player, bytes); };
    if (barbarian_end) scouts.emplace(definitions, context, *liveMap, sites, *barbarian_end);
    source.global_ai = &global_ai;
    try {
        // The camp subset omits GameSpeeds. Use the roster's economic speed
        // for the three scaled horizons and final fixed value at 0x20f6cb0..0x20f6d48.
        if (scouts) global_ai.m_valueHorizons = {grants.AdjustForGameSpeed(50), grants.AdjustForGameSpeed(100),
                                                grants.AdjustForGameSpeed(200), 50};
        global_ai.Initialize();
        using Factory = GameCore::AI::BehaviorTree::Factory;
        Factory::RegisterComponent("BehaviorTreeFactory", &Factory::CreateComponent);
        for (const auto& entry : source.m_kComponentRegistry)
            source.AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
        {
            // The camp catalog has no behavior trees. Keep it out of
            // tree loading and restore it before scout initialization or teardown.
            struct RestoreDatabase {
                GameCore::Context::Instance& context;
                GameCore::Context::Instance::Connection previous = std::move(context.m_pGameplayDatabase);
                ~RestoreDatabase() { context.m_pGameplayDatabase = std::move(previous); }
            } restore{definitions};
            if (gameplayCatalog) {
                using namespace GameCore::Definition;
                definitions.m_pGameplayDatabase = gameplayCatalog->connection();
                DefinitionCollectionBuilder builder(definitions.GetGameplayDatabase());
                auto& repo = *definitions.m_pkDefinitions;
                builder.BuildCollection<BehaviorTreeCollectionBuilder>(
                    const_cast<BehaviorTreeCollection&>(repo.GetBehaviorTreeDefinitions()));
                builder.BuildCollection<NodeDefinitionCollectionBuilder>(
                    const_cast<NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions()));
            }
            Factory::Edit().Initialize();
        }
        if (scouts) scouts->initialize();
        global_ai.InitializeAiSystems();
    } catch (...) {
        scouts.reset();
        source.UninitializeComponents();
        while (!source.m_kComponentRegistry.empty()) source.m_kComponentRegistry.pop_back();
        while (!source.live.empty()) source.live.pop_back();
        global_ai.Uninitialize();
        source.global_ai = nullptr;
        throw;
    }
    source.cities.clear();
}

void GameSession::Hotseat::bind_npcs(const GameCore::Game::GlobalParameters& rules, Id handicap) {
    auto& free = free_owner.emplace(*this, 62);
    auto& barbarian = barbarian_owner.emplace(*this, 63);
    npc_game.occupants = &grants.occupants;
    npc_game.subscribe = [this](NpcGame::Signal signal, NpcGame::Receiver receiver) -> NpcGame::Handle {
        if (signal == NpcGame::Signal::location) return BindCampLocation(game, receiver);
        if (signal == NpcGame::Signal::city_spotted) {
            auto* manager = std::get<GameCore::Barbarian::Manager*>(receiver);
            return game.GetSignals().plot_revealed.Subscribe([manager](const auto* unit, const auto* plot) {
                manager->UnitSawPlot(*unit, *plot);
            });
        }
        if (signal != NpcGame::Signal::turn_activate) return {};
        auto* manager = std::get<GameCore::Barbarian::Manager*>(receiver);
        auto& listeners = barbarian_owner->control.listeners;
        listeners.emplace_back(manager);
        return [&listeners, manager] {
            std::erase_if(listeners, [manager](const auto& entry) {
                const auto* bound = std::get_if<GameCore::Barbarian::Manager*>(&entry);
                return bound && *bound == manager;
            });
        };
    };
    free_cities.Initialize(npc_game);
    free_cities.InitializePlayer(free.player, config.slots[62], [this](Id id) {
        if (sight) sight->RevealAllPlots(id);
    });
    owners.free_cities = &free_cities;
    free.control.listeners.emplace_back(&free_cities);

    auto& state = players.at(63).upkeep;
    auto& k = knowledge.emplace(techs, civics, state.techs, state.culture, state.research_effects);
    k.tech_percent = rules.BARBARIAN_TECH_PERCENT();
    for (const auto& tech : techs.definitions) k.free_techs.push_back(tech.IsBarbarianFree());
    for (const auto& civic : civics.definitions) k.free_civics.push_back(civic.IsBarbarianFree());
    barbarians.Initialize(npc_game);
    barbarians.control = &barbarian.control;
    barbarians.global_ai = &global_ai;
    barbarians.knowledge = &k;
    for (auto id : game.lists.majors) {
        const auto& major = players.at(id).state;
        barbarians.alive_majors.push_back({id, major.techs, major.culture, config.slots[id].IsHuman(), handicap});
    }
    std::vector<Id> camps;
    for (Id i = 0; i < std::ssize(improvements.definitions); ++i)
        if (improvements.definitions[i].IsBarbarianCamp()) camps.push_back(i);
    barbarians.InitializePlayer(barbarian.player, config.slots[63], 0, camps, rules.BARBARIAN_CAMP_MAX_PER_MAJOR_CIV());
    if (camps.empty()) return;

    barbarians.first_percent = rules.BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD();
    barbarians.min_city = rules.BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY();
    barbarians.min_camp = rules.BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP();
    barbarians.extra_distance = rules.BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY();
    barbarians.boldness_per_turn = rules.BARBARIAN_BOLDNESS_PER_TURN();
    barbarians.max_throttle_per_raid = rules.BARBARIAN_MAX_THROTTLE_PER_RAID();
    barbarians.lower_throttle_per_difficulty = rules.BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY();
    barbarians.handicap = [handicap](Id) { return handicap; };
    // One inland tribe definition and name on this single continuous land area.
    if (barbarians.types.empty()) barbarians.types = {{.names = {0}}};
    barbarians.names = {{0}};
    barbarians.plots.assign(map.GetPlotCount(), {.region = 0, .area_size = static_cast<Id>(map.GetPlotCount())});
    barbarians.BindCamps(improvements);
    if (!npc_units.empty()) {
        grants.barbarians = &barbarians;
        players.at(63).roster.manager.unit_end = &barbarian_end.emplace(lifetime.emplace(cities), barbarian.player);
        barbarian.player.unit_initialized = [this](NpcUnit& view) {
            barbarian_owner->control.units.push_back(&view);
            game.GetSignals().unit_initialized.Emit(view.record, nullptr);
        };
    }
    barbarians.OnGameStarted(std::array{0});
}

void GameSession::Hotseat::prepare_camp_units(CampUnitRules rules) {
    auto& tribe = barbarians.types.emplace_back();
    tribe.names = {0};
    tribe.spawn_interval = rules.interval;
    tribe.defender = "CLASS_ANTI_CAVALRY";
    tribe.scout = "CLASS_RECON";
    tribe.melee = "CLASS_MELEE";
    tribe.ranged = "CLASS_RANGED";
    barbarians.create_initial_units = !config.IsWorldBuilderEditor();

    // Resolve the NPC and placement rows together, preserving collection indices.
    npc_units = {
        {.name = "UNIT_SPEARMAN", .tags = {tribe.defender}, .combat = 25, .domain = 2,
         .tech = rules.defender_tech, .base_moves = 2},
        {.name = "UNIT_SCOUT", .tags = {tribe.scout}, .combat = 10, .domain = 2, .base_moves = 3},
        {.name = "UNIT_WARRIOR", .tags = {tribe.melee}, .combat = 20, .domain = 2, .base_moves = 2},
        {.name = "UNIT_SLINGER", .tags = {tribe.ranged}, .combat = 5, .domain = 2,
         .ranged_combat = 15, .base_moves = 2}};
    for (const auto& row : npc_units) {
        grants.types.push_back({.hash = GameCore::Utilities::MakeHash(row.name.c_str()),
            .formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_LAND_COMBAT"),
            .domain = row.domain, .base_moves = row.base_moves, .combat = row.combat, .ranged = row.ranged_combat,
            .sight = 2, .range = row.ranged_combat ? 1 : 0, .attack = true, .tech = row.tech});
    }
    grants.plot = [this](const auto& unit, const auto& plot) {
        const auto& tile = terrain.plots.at(plot.index);
        return init::PlacementPlot{.terrain = tile.terrain, .owner = tile.owner, .impassable = tile.impassable,
            .revealed = sight->GetVisibility(unit.owner).IsRevealed(plot.index), .water = tile.IsWater(defs),
            .district = tile.GetDistrictType() != -1, .borders_closed = tile.owner != -1 && tile.owner != unit.owner,
            .improvement = tile.GetImprovementType() != -1, .city = cities.plots.at(plot.index).city};
    };
    grants.unit_sight = &unit_sight.emplace(grants, terrain, *sight);
}

void GameSession::Hotseat::refresh_decisions(Id id) {
    auto& player = players.at(id);
    auto& current = player.pending.decisions;
    if (auto it = capitals.find(id); it != capitals.end()) {
        const auto& city = it->second.city;
        player.target = city.GetComponentID();
        player.decision = {city.key.id, city.IsDelayedDeath(), !city.queue.Front()};
        current.cities = {&player.decision, 1};
    }
    const auto& tech = player.state.techs;
    current.researching_tech = tech.GetResearchingTech();
    current.more_to_research = tech.MoreToResearch(techs);
    current.can_research_current = tech.CanResearch(techs, current.researching_tech);
    const auto& culture = player.state.culture;
    current.progressing_civic = culture.GetProgressingCivic();
    current.more_civics = culture.MoreCivics(civics);
    current.can_progress_current = culture.CanProgress(civics, current.progressing_civic);
}

orders::Manager& GameSession::Hotseat::operations(Id id) {
    auto& owner = players.at(id);
    auto& manager = owner.operations;
    if (manager.unlock) {
        owner.unlock.cost = owner.state.policies.GetCostToUnlockPolicies(owner.policy_context);
        owner.unlock.with_faith = policies.unlock.GovernmentUnlockWithFaith();
    }
    manager.turn_active = turns.players[id].IsTurnActive();
    manager.strategic_commands = turns.IsAllowStrategicCommands(id);
    return manager;
}

void GameSession::Hotseat::choose(Id id, bool science, Id index) {
    require(context.PlayerDecisionReady(id));
    auto& player = players.at(id).state;
    require(science ? player.techs.CanResearch(techs, index) : player.culture.CanProgress(civics, index));
    const auto type = science ? orders::Operation::research : orders::Operation::progress_civic;
    orders::Parameters params{{science ? orders::Key::tech : orders::Key::civic, Hash(index)}};
    submit(id, type, params);
}

void GameSession::Hotseat::submit(Id id, orders::Operation type, const orders::Parameters& params) {
    auto& manager = operations(id);
    require(orders::CanStartPlayerOperation(manager, type, params, false));
    GameCore::Cache::Player::Instance current{turns, id, manager.turn_active};
    std::array<const GameCore::Cache::Player::Instance*, 64> cache{};
    cache[id] = &current;
    orders::RequestPlayerOperation({cache, [this](const auto& m) { context.BroadcastMessage(m); }},
                                   manager, type, params);
    context.ProcessMessages();
}

void GameSession::Hotseat::bind_government(Id id) {
    auto& owner = players.at(id);
    auto& upkeep = owner.upkeep;
    auto& state = owner.state;
    owner.operations.unlock = &owner.unlock;
    policy_world.players[id] = &owner.policy_commands;
    upkeep.culture_turn.policies = &state.policies;
    upkeep.culture_turn.context = &owner.policy_context;
    upkeep.influence.owner = id;
    upkeep.influence.parent = &game.players[id];
    upkeep.influence_context.governments = influence_rows;
    state.culture.game_signals = &game.GetSignals();
    game.players[id].InitializeListeners(*this);
    owner.policy_commands.signal = upkeep.culture_turn.policy_signal =
        [this, id](const auto&, auto event, Id value) { policy_effect(id, event, value); };
    state.policies.SetReplacedPolicySlot(owner.policy_context, 2, 4, true);
    state.policies.SetCurrentGovernment(owner.policy_context, chiefdom, owner.policy_commands.signal);
}

// Supply the small scenario's resolved modifier definitions and subjects.
// GameplayEvents retains one modifier owner per government or policy.
void GameSession::Hotseat::bind_policy_yields() {
    namespace m = Modifiers;
    using m::Events::Source;
    // The Palace is present throughout the scenario. Resolve its requirement
    // at setup. The native factories resolve both the yield names and amounts.
    m::EffectBindings bindings;
    bindings.cities = &cities;
    auto& library = bindings.modifiers;
    const auto owned = GameCore::Utilities::MakeHash("COLLECTION_PLAYER_CITIES");
    const auto capital = GameCore::Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_CITY");
    const auto one = GameCore::Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_CHANGE");
    const auto all = GameCore::Utilities::MakeHash("EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE");
    const auto owned_bonus = GameCore::Utilities::MakeHash("MODIFIER_PLAYER_CITIES_ADJUST_CITY_YIELD_CHANGE");
    const auto capital_bonus = GameCore::Utilities::MakeHash("MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_CITY_YIELD_CHANGE");
    const auto palace_bonus = GameCore::Utilities::MakeHash("MODIFIER_PLAYER_CITIES_ADJUST_CITY_ALL_YIELDS_CHANGE");
    library.rows = {{owned, one, owned_bonus}, {capital, one, capital_bonus}, {owned, all, palace_bonus}};
    library.collections = {
        std::make_shared<m::CollectionFactory>(subjects.Factory(owned, GameEffects::Collections::PlayerCities::GetTypeName()).value()),
        std::make_shared<m::CollectionFactory>(subjects.Factory(capital, GameEffects::Collections::PlayerCapitalCity::GetTypeName()).value())
    };
    auto& government_modifiers = policy_effects.emplace(objects.pool, std::move(bindings)).GetModifierSystem();
    events.emplace(objects, government_modifiers);
    for (auto& [id, capital] : capitals) {
        auto& city = capital.city;
        auto& subject = yield_cities[id];
        subject = {objects.MakeObject(&city), city.key, city.IsCapital(), city.IsDelayedDeath()};
        yield_players[id] = {.object = objects.MakeObject(&game.players[id]), .id = id, .cities = {&subject}};
    }
    subjects.player = [this](Id id) { return &yield_players.at(id); };

    const auto add = [this, &government_modifiers](Source source, Id index, const char* name, Hash type, const char* yield = nullptr) {
        auto& rule = objects.rules[{source, index}];
        rule.hash = source == Source::policy ? policies.policies[index].hash : policies.governments[index].hash;
        rule.modifiers.emplace_back(name);
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = name;
        def->type = type;
        if (yield) def->EditArguments().emplace_back("YieldType", yield);
        def->EditArguments().emplace_back("Amount", "1");
        government_modifiers.AddModifierDefinition(def);
    };
    add(Source::policy, god_king, "GOD_KING_GOLD", capital_bonus, "YIELD_GOLD");
    add(Source::policy, god_king, "GOD_KING_FAITH", capital_bonus, "YIELD_FAITH");
    add(Source::policy, urban_planning, "URBAN_PLANNING_ALLCITYPRODUCTION", owned_bonus, "YIELD_PRODUCTION");
    add(Source::government, autocracy, "AUTOCRACY_CAPITAL", palace_bonus);
    game.game_effects = &government_modifiers;
}

// SlotsBuilt alone does not enact a restored policy. The archived Autocracy
// city has +1 production, even with Urban Planning restored to slot 1.
void GameSession::Hotseat::policy_effect(Id id, Policies::Signal event, Id value) {
    using enum Simulation::Policies::Signal;
    auto& owner = players.at(id);
    auto& u = owner.upkeep;
    const bool anarchy = GameCore::Player::Culture::IsInAnarchy(owner.state.policies);
    u.science.in_anarchy = u.gold.in_anarchy = anarchy;
    u.culture_turn.yield.in_anarchy = u.faith->inputs.in_anarchy = anarchy;
    const auto* player = &game.players[id];
    if (event == PolicyAdded) events->OnPolicyEnacted_AttachGameEffects(player, value);
    if (event == PolicyRemoved || event == PolicyObsoleted) events->OnPolicyRetracted_DetachGameEffects(player, value);
    if (event == GovernmentAdded) events->OnGovernmentEnacted_AttachGameEffects(player, value);
    if (event == GovernmentRemoved) events->OnGovernmentRetracted_DetachGameEffects(player, value);
}

CivicsCommands::Cache GameSession::Hotseat::policy_cache(Id id) {
    require(capitals.contains(id));
    return {policy_world, {turns, id, turns.players[id].IsTurnActive()},
            [this](const auto& message) { context.BroadcastMessage(message); }};
}

void GameSession::Hotseat::change_policy(Id id, std::string_view command, Hash value, Id slot) {
    require(context.PlayerDecisionReady(id) && turns.IsAllowStrategicCommands(id));
    auto cache = policy_cache(id);
    auto& owner = players.at(id);
    auto& state = owner.state.policies;
    require(!GameCore::Player::Culture::IsInAnarchy(state));
    if (command == "government") {
        require(!cache.GovernmentChangeMade() && cache.CanChangeGovernment(value));
        require(cache.RequestChangeGovernment(value));
    } else if (command == "consider-government") {
        require(!cache.GovernmentChangeConsidered() && cache.CanChangeGovernmentAtAll());
        cache.SetGovernmentChangeConsidered(true);
        return;
    } else if (command == "unlock-policies") {
        const auto cost = cache.GetCostToUnlockPolicies();
        require(cost > 0 && owner.state.treasury.GetGoldBalance() >= std::int64_t{cost} * 256);
        submit(id, orders::Operation::unlock_policies, {});
        return;
    } else {
        require(cache.GetCostToUnlockPolicies() == 0);
        if (command == "clear-policy") {
            require(state.GetSlotPolicy(slot) != -1 && cache.RequestClearSlot(slot));
        } else {
            require(cache.CanSlotPolicy(value, slot) && !cache.IsPolicyObsolete(value));
            require(cache.RequestEnactPolicy(value, slot));
        }
    }
    context.ProcessMessages();
}

void GameSession::Hotseat::inspect_policies(Id id, std::ostream& out) {
    auto cache = policy_cache(id);
    const auto& owner = players.at(id);
    const auto& state = owner.state.policies;
    const auto& u = owner.upkeep;
    const auto end = cache.GetAnarchyEndTurn();
    out << state.current << ' ' << (end == -1 ? -1 : state.pending) << ' ' << end
        << ' ' << cache.GetCostToUnlockPolicies() << ' ' << u.influence.GetPointsEarned()
        << ' ' << u.influence.GetPointsPerTurn(u.influence_context) << ' ' << state.GetNumPolicySlots();
    for (const auto& slot : state.slots) out << ' ' << slot.type << ' ' << slot.policy;
    for (auto government : {chiefdom, autocracy}) {
        const bool available = end == -1 && !cache.GovernmentChangeMade() && cache.CanChangeGovernment(government);
        out << ' ' << (available ? cache.GetAnarchyTurns(government) : -1);
    }
    out << '\n';
}

void GameSession::Hotseat::build(Id id, Hash city, Hash building) {
    require(context.PlayerDecisionReady(id));
    auto& cache = capitals.at(id).cache;
    cache.player.SetTurnActive(turns.players[id].IsTurnActive());
    Data::TypedVariantMap fields;
    fields.SetVariant(0xb5361112, building);
    const auto type = CityBuildOperation::hash;
    // The preview tests missing research. Execution alone can discard an
    // ineligible order when it reaches the front of the production queue.
    require(cache.CanStartOperation(id, city, type, fields, true) &&
            cache.CanStartOperation(id, city, type, fields, false));
    CityOperations::RequestCityOperation(cache, id, city, type, fields);
    context.ProcessMessages();
}

void GameSession::Hotseat::city_order(Id id, Hash city, Hash command, const commands::Arguments& args) {
    require(capitals.contains(id) && context.PlayerDecisionReady(id) && capitals.at(id).city.key.id == city);
    const commands::Target target{GameCore::PlayerTypes(id), city, commands::Target::UNDEFINED};
    CityCommandResults preview;
    require(command_cache.CanStartCommand(target, command, args, true, &preview));
    if (command == CityCommand::manage_citizen || args.contains(commands::Key::plot)) {
        // Both previews list the whole city. Validate the specific choice before sending.
        const auto plot = map.GetPlotIndex({Id(args.at(commands::Key::x)), Id(args.at(commands::Key::y))});
        const auto found = std::ranges::find(preview.plots, Hash(plot));
        require(found != preview.plots.end());
        if (command == CityCommand::manage_citizen)
            require(preview.capacities.at(found - preview.plots.begin()) > 0);
        else {
            const auto& purchase = capitals.at(id).purchase;
            require(purchase.treasury.CanAffordPlot(city, map.GetPlotXY(plot), purchase));
        }
    }
    require(command_cache.CanStartCommand(target, command, args));
    command_cache.RequestCommand(target, command, args);
    context.ProcessMessages();
}

void GameSession::Hotseat::show_plots(Id id, std::ostream& output) const {
    require(capitals.contains(id));
    const auto& city = capitals.at(id).city;
    const auto ctx = command_world.Resolve({GameCore::PlayerTypes(id), city.key.id, GameCore::Player::ComponentID::UNDEFINED});
    CityCommandResults result;
    require(ctx && ctx->GetManagedPlots(&result));
    output << result.plots.size();
    for (std::size_t i = 0; i < result.plots.size(); ++i)
        output << ' ' << result.plots[i] << ' ' << result.workers[i]
               << ' ' << result.capacities[i] << ' ' << result.forced[i];
    output << '\n';
}

void GameSession::Hotseat::end(Id id, Hash reason) {
    require(id >= 0 && id == turns.ActivePlayer() && !context.HasPendingMessages());
    require(turns.players[id].human && context.PlayerDecisionReady(id));
    context.RequestAction(Messages::Action::end_turn, id, {{Messages::Action::subtype, reason}});
    context.ProcessMessages();
}

void GameSession::Hotseat::step() {
    if (context.HasPendingMessages()) {
        context.ProcessMessages();
        return;
    }
    const auto id = turns.ActivePlayer();
    require(id == -1 || !context.PlayerDecisionReady(id));
    turns.GameUpdate(*this);
}

void GameSession::Hotseat::status(std::ostream& output) const {
    const auto active = turns.ActivePlayer();
    output << turns.turn << ' ' << turns.phase << ' ' << active << ' '
           << context.PlayerDecisionReady(active) << ' ' << context.HasPendingMessages() << '\n';
}

GameSession::GameSession() = default;
GameSession::~GameSession() {
    if (!live) return;
    Hotseat::ActiveGame active(*live, game);
    for (auto& disconnect : live->barbarians.handles)
        if (disconnect) disconnect();
    // City builds own subscriptions and may still refer to player trees.
    // Retire them before the scout services and global components go away.
    for (auto* npc : {&*live->free_owner, &*live->barbarian_owner}) {
        for (auto& city : live->cities.players.at(npc->player.id).cities.Native())
            city.ReleaseCityBuildAI();
        npc->cities.Uninitialize();
    }
    live->scouts.reset();
    live->grants.barbarians = nullptr;
    live->land.shutting_down = true;
    for (auto& [id, capital] : live->capitals) {
        live->owners.DestroyAll(capital.city);
        capital.city.queue.effects.districts = nullptr;
    }
    live->sites.players.clear();
    for (auto& [id, player] : live->players) {
        player.districts.Uninitialize();
        live->game.players.at(id).districts = nullptr;
    }
    live->game.GetSignals().build = nullptr;
    live->game.visibility = nullptr;
    game.UninitializeComponents();
    live->global_ai.Uninitialize();
    game.global_ai = nullptr;
    // Destroy effects and the NPC managers while their owner lookups still
    // use this session's stream. ActiveGame then restores the previous game.
    live.reset();
}
const GameSession::Hotseat& GameSession::state() const {
    if (!live) throw std::logic_error("hotseat has not started");
    return *live;
}
const Initialization::StartingGrants& GameSession::units() const { return state().grants; }
const GameCore::Phase::Processor& GameSession::turns() const { return state().turns; }
const PlayerUpkeep& GameSession::player(Id id) const { return state().players.at(id).upkeep; }
const GameCore::City::Instance& GameSession::capital(Id id) const { return state().capitals.at(id).city; }
const GameCore::Barbarian::Manager& GameSession::barbarians() const { return state().barbarians; }
bool GameSession::ready(Id id) const { return state().context.PlayerDecisionReady(id); }
bool GameSession::processing() const { return state().turns.IsAiProcessing(state().context.effects); }
bool GameSession::has_pending_messages() const { return state().context.HasPendingMessages(); }

void game_command(std::istream& input, std::ostream& output, GameSession& session) {
    std::string line;
    if (!std::getline(input, line)) throw std::invalid_argument("missing game command");
    std::istringstream fields(line);
    std::string command;
    fields >> command;
    auto& game = session.game;
    if (!session.live) {
        if (command != "hotseat" && command != "hotseat-rules" && command != "hotseat-camps") {
            std::istringstream standalone(line);
            game_command(standalone, output, game);
            return;
        }
        const auto first = number<Hash>(fields);
        const auto second = number<Hash>(fields);
        std::string catalog;
        std::optional<CampRules> camps;
        if (command == "hotseat-camps") {
            camps = CampRules{number<Id>(fields), number<Id>(fields)};
            require(camps->terrain >= 0 && camps->terrain <= 2 && camps->handicap >= 0 && camps->handicap <= 7);
            fields >> std::ws;
            if (!fields.eof()) {
                std::string option;
                require(bool(fields >> option) && option == "units");
                const auto tech = number<Id>(fields), interval = number<Id>(fields);
                require(tech >= -1 && tech <= 1 && interval > 0 && interval <= (INT32_MAX >> 8));
                camps->units = CampUnitRules{tech, interval};
            }
        }
        if (command == "hotseat-rules")
            require(bool(fields >> std::quoted(catalog)) && !catalog.empty());
        finish(fields);
        require(game.initialized && game.cities.size() == 2 && first != second);
        for (auto id : {first, second})
            require(id != UINT32_MAX && game.cities.contains(id) && game.cities.at(id).population <= 2);
        session.live = std::make_unique<GameSession::Hotseat>(game, first, second, catalog, camps);
        session.live->status(output);
        return;
    }
    auto& live = *session.live;
    GameSession::Hotseat::ActiveGame active(live, game);
    if (command == "camps") {
        finish(fields);
        output << live.barbarians.num_camps;
        for (const auto& tribe : live.barbarians.tribes)
            if (tribe.IsAlive() && tribe.camp.IsValid()) output << ' ' << live.map.GetPlotIndex(tribe.camp);
        output << '\n';
        return;
    }
    if (command == "camp-units") {
        finish(fields);
        require(live.barbarian_end.has_value());
        const auto& roster = live.barbarian_owner->player.units;
        output << roster.size();
        for (const auto* view : roster) {
            const auto& unit = *view->record;
            output << ' ' << unit.GetID() << ' ' << live.npc_units.at(unit.type).name << ' '
                   << unit.GetBarbarianTribeIndex() << ' ' << unit.ai_type << ' ' << live.map.GetPlotIndex(unit.GetLocation());
        }
        output << '\n';
        return;
    }
    if (command == "builders") {
        finish(fields);
        require(!live.units && !live.sight && live.turns.new_game);
        auto& units = live.units.emplace(live.improvements, live.context, live, live.mining);
        for (auto& [id, capital] : live.capitals) {
            units.add(live.players.at(id).roster, capital.city);
            capital.city.growth.housing.area = &capital.area;
        }
    } else if (command == "step" || command == "status") {
        finish(fields);
        if (command == "step") live.step();
    } else {
        const auto id = number<Id>(fields);
        if (command == "unit") {
            finish(fields);
            require(live.units && live.capitals.contains(id));
            live.units->inspect(id, output);
            return;
        } else if (command == "improve") {
            const auto unit = number<Hash>(fields);
            const auto type = number<Id>(fields);
            finish(fields);
            require(live.units && live.units->improve(id, unit, type));
        } else if (command == "move") {
            const auto unit = number<Hash>(fields);
            const auto plot = number<Id>(fields);
            finish(fields);
            require(live.units && live.units->move(id, unit, plot));
        } else if (command == "end" || command == "force") {
            finish(fields);
            live.end(id, command == "end" ? 0xb6fa1284u : 0x720b6468u);
        } else if (command == "technologies" || command == "civics") {
            finish(fields);
            require(live.capitals.contains(id));
            const auto& player = session.player(id);
            const bool science = command == "technologies";
            std::vector<Id> choices;
            if (science) {
                for (auto type : live.techs.GetActiveTechs()) {
                    const auto index = static_cast<Id>(type);
                    if (player.techs.CanResearch(live.techs, index)) choices.push_back(index);
                }
            } else {
                for (auto type : live.civics.GetActiveCivics()) {
                    const auto index = static_cast<Id>(type);
                    if (player.culture.CanProgress(live.civics, index)) choices.push_back(index);
                }
            }
            output << choices.size();
            for (auto index : choices) {
                const auto& name = science ? live.techs.definitions[index].type_name
                                           : live.civics.definitions[index].type_name;
                const auto cost = science ? player.techs.GetResearchCost(live.techs, index)
                                          : player.culture.GetCultureCost(live.civics, index);
                output << ' ' << index << ' ' << (name.empty() ? "-" : name) << ' ' << cost;
            }
            output << '\n';
            return;
        } else if (command == "research" || command == "civic") {
            const auto index = number<Id>(fields);
            finish(fields);
            live.choose(id, command == "research", index);
        } else if (command == "policies") {
            finish(fields);
            live.inspect_policies(id, output);
            return;
        } else if (command == "government" || command == "policy" || command == "clear-policy" ||
                   command == "unlock-policies" || command == "consider-government") {
            const auto value = command == "government" || command == "policy" ? number<Hash>(fields) : 0;
            const auto slot = command == "policy" || command == "clear-policy" ? number<Id>(fields) : -1;
            finish(fields);
            live.change_policy(id, command, value, slot);
        } else if (command == "build") {
            const auto city = number<Hash>(fields);
            const auto building = number<Hash>(fields);
            finish(fields);
            live.build(id, city, building);
        } else if (command == "buy-building") {
            const auto city = number<Hash>(fields);
            const auto building = number<Hash>(fields);
            finish(fields);
            require(live.capitals.contains(id) && (building == monument || building == granary));
            const auto at = live.capitals.at(id).city.GetLocation();
            live.city_order(id, city, CityCommand::purchase,
                {{commands::Key::building, building_hashes[building]}, {commands::Key::yield, Hash(PurchaseYield::gold)},
                 {commands::Key::x, Hash(at.x)}, {commands::Key::y, Hash(at.y)}});
        } else if (command == "citizen" || command == "buy-plot") {
            const auto city = number<Hash>(fields);
            const auto* plot = live.map.GetPlot(number<Id>(fields));
            finish(fields);
            require(plot);
            const bool buy = command == "buy-plot";
            commands::Arguments args{{buy ? commands::Key::plot : commands::Key::citizen, 0},
                {commands::Key::x, Hash(plot->location.x)}, {commands::Key::y, Hash(plot->location.y)}};
            if (buy) args.emplace(commands::Key::yield, Hash(PurchaseYield::gold));
            live.city_order(id, city, buy ? CityCommand::purchase : CityCommand::manage_citizen, args);
        } else if (command == "land") {
            finish(fields);
            require(live.capitals.contains(id));
            const auto& purchase = live.capitals.at(id).purchase;
            std::vector<Hash> plots;
            if (purchase.plot_purchase_enabled) (void)purchase.CanPurchasePlots(&plots);
            output << plots.size();
            for (auto plot : plots)
                output << ' ' << plot << ' ' << purchase.GetPlotPurchaseCost(live.map.GetPlotXY(plot));
            output << '\n';
            return;
        } else if (command == "focus") {
            const auto city = number<Hash>(fields);
            const auto yield = number<Hash>(fields);
            const auto mode = number<Hash>(fields);
            const auto enabled = number<Hash>(fields);
            finish(fields);
            require(yield < live.defs.yields.size() && mode <= 1 && enabled <= 1);
            live.city_order(id, city, CityCommand::set_focus,
                {{commands::Key::yield, yield}, {commands::Key::flags, mode}, {commands::Key::enabled, enabled}});
        } else if (command == "plots") {
            finish(fields);
            live.show_plots(id, output);
            return;
        } else if (command == "inspect") {
            finish(fields);
            require(live.capitals.contains(id));
            const auto& city = session.capital(id);
            const auto& u = session.player(id);
            output << city.key.id << ' ' << city.city.population << ' ' << city.city.growth.GetFood()
                   << ' ' << city.queue.GetCurrentProductionBuilding() << ' ' << city.queue.GetCurrentBuildProgress()
                   << ' ' << u.treasury.GetGoldBalance() << ' ' << game.gameplay.calls;
            for (const auto* queue : {&u.techs.GetResearchQueue(), &u.culture.GetCivicQueue()}) {
                output << ' ' << queue->size();
                for (auto item : *queue) output << ' ' << item;
            }
            output << '\n';
            return;
        } else throw std::invalid_argument("unsupported hotseat command");
    }
    live.status(output);
}

} // namespace Simulation
