#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "PlotRows.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Destroy.hpp"
#include "Simulation/CityTransfer/Entries.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "ResearchFixture.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/AI/AllPlayersAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"
#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "DefinitionContext.hpp"
#include "YieldEffectFixture.hpp"
#include "BehaviorTreeGame.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/SurpriseWarEvaluator.hpp"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameEffects/Effects/BuildingOverrides.hpp"
#include "GameEffects/Requirements/Conquest.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/City/Districts.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Yields.hpp"
#include "GameEffects/Effects/Yields.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameEffects/Effects/Purchase.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/Effects/EnvoyOrders.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <tuple>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace GameCore::AI {

// The public deal accessors reevaluate joint and third-party war. Inspect the
// initial contact results directly without executing any deal callbacks.
struct DiplomaticContactTest {
    static bool registered(const DiplomaticActionEvaluators& registry, unsigned i, bool expected) {
        return i < registry.m_costs.size() && i < registry.m_desirabilities.size() &&
               bool(registry.m_costs[i]) == expected && bool(registry.m_desirabilities[i]) == expected;
    }
    static bool cached(const DiplomaticActionHandler& handler, unsigned i, FixedPoint cost, FixedPoint value) {
        return i < handler.m_cost.size() && i < handler.m_desirability.size() &&
               handler.m_cost[i] == cost && handler.m_desirability[i] == value;
    }
};

} // namespace GameCore::AI

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

void TestCityInitializationBase();
void TestCityInitializationParameters();
void TestOriginalAICities(Simulation::Initialization::Initializer&, GameCore::City::Instance&, GameCore::City::Instance&);
void TestDiplomaticActionContract();
void TestDiplomaticActionEvaluators();
void TestDiplomaticActionHandler();
void TestDiplomaticAllianceEvaluators();
void TestDiplomaticAccessEvaluators();
void checkProposeDealEvaluator();
void checkProposePeaceEvaluator();

namespace {
using namespace Simulation;
using namespace Simulation::CityTransfer;
namespace init = Simulation::Initialization;
constexpr Int free_id = 5;
constexpr PlotCoord center{12, 8};
constexpr Hash first = 65536;
using Notice = std::tuple<Int, Hash, Int>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    Simulation::World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    CityTransfer::World world{cities, &ages};
    CityTransfer::Player source{world, 0};
    GameCore::AI::ValueManager defs;
    GameCore::Map::Improvement::Yields plots{map, defs};
    std::vector<NpcUnitDefinition> units;
    NpcPlayer npc{free_id, plots, units};
    GameCore::FreeCities::Manager free{&npc};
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
        cities.workers = [](GameCore::City::Instance& city) {
            WorkerInputs inputs{city.key};
            inputs.food_surplus_q8 = [] { return 0; };
            return inputs;
        };
        world.free_cities = &free;
        world.effects.signal = [&](Step step, GameCore::City::Instance&, Int) { steps.push_back(step); };
        world.effects.report = [&](Hash type, const GameCore::City::Instance&, Int) { reports.push_back(type); };
        world.effects.notify = [&](Int id, Hash type, const GameCore::City::Instance& city) {
            notices.emplace_back(id, type, city.key.owner);
        };
        world.effects.revealed = [](Int id, PlotCoord) { return id == 2; };
        world.effects.update_blocking = [&](Int id) { updates.push_back(id); };
        world.RefreshViews();
    }

    GameCore::City::Instance& create(Int owner = 0, PlotCoord where = center, bool capital = false) {
        FoundCity::Parameters params{owner, capital, capital, init::none, 8, "Harbor"};
        auto* city = cities.Create(owner, params, where, false);
        check(city != nullptr, "fixture placement");
        world.RefreshViews();
        return *city;
    }

    GameCore::City::Instance& only(Int owner) {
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
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, Simulation::Religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, Simulation::Religion::FaithItem, Int) override {}
    void Notify(Int, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    Int faith_reports = 0;
    void Report(Int, Simulation::Religion::FaithReport report) override {
        if (report == Simulation::Religion::FaithReport::rate) ++faith_reports;
    }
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

void influenceReligion(Fixture& f, Influence::EnvoyOrders& envoys, GameEffects::Instance& effects) {
    using GameCore::AI::GrantInfluenceEvaluator;
    using GameCore::FixedPoint;
    auto& owner = f.game.players[0];
    auto& other = f.game.players[5];
    auto& sender = envoys.players.at(0);
    auto& target = envoys.players.at(5);
    auto& influence = sender.influence;
    auto& capital = f.only(5);
    auto& home = f.only(0);
    envoys.relations.SetHasMet(0, 5, 1);
    check(sender.faith && target.faith && f.cities.GetOriginalCapitalCity(5) == &capital,
          "the envoy world uses the live player religions and original city-state capital");
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    const auto grant = [&] { return GrantInfluenceEvaluator::Desirability(owner, other, &owner.GetDiplomaticAI()); };
    const auto pay = [&] {
        return influence.GiveTokenToPlayer(envoys.Owner(0), envoys.Target(5, 0), envoys, sender.observe);
    };

    influence.SetTokensPerThreshold(1);
    influence.SetTokensToGive(3);
    home.faith.SetMajorityReligion(1);
    capital.faith.SetMajorityReligion(1);
    check(!influence.GetDuplicateTokensWhenSameReligion() && pay() && pay() &&
          envoys.GetTokensReceived(5, 0) == 2 && influence.GetTokensToGive() == 1,
          "matching majorities alone give one token per paid order");
    envoys.SetTokensReceived(5, 1, 4);
    check(envoys.GetSuzerain(5) == 1 && target.faith->suzerain == 1 && grant() == FixedPoint{58},
          "two current tokens plus balance and next threshold tie the rival and reach the amphitheater");

    // The frozen catalog defines this Amount=1 effect without a TraitModifiers link.
    auto& grants = owner.roster->grants;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, resources};
    upkeep.influence_context.owner = envoys.Owner(0);
    owner.roster->manager.upkeep = &upkeep;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    Modifiers::Events::Objects objects{f.cities, f.plots, {}};
    auto subject = std::make_shared<GameEffects::Objects::Player>(objects, &owner, 0, 0);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"Amount", "1"}};
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), subject};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> factory;
    auto duplicate = factory.Create(params);
    check(duplicate && duplicate->Apply(subject, 0) &&
          influence.GetDuplicateTokensWhenSameReligion() == 1 && grant() == FixedPoint{58},
          "a shared majority without a founder does not double the projection");
    f.religions.religions.Edit().push_back(GameCore::Game::ReligionData::Founded(1, 0, false, 1));
    capital.faith.SetMajorityReligion(2);
    check(grant() == FixedPoint{58}, "original capital has a different majority");
    capital.faith.SetMajorityReligion(1);
    capital.original_capital = false;
    check(grant() == FixedPoint{58}, "a replacement capital cannot satisfy the original-capital test");
    capital.original_capital = true;
    home.faith.SetMajorityReligion(2);
    check(grant() == FixedPoint{116} && influence.GetTokensToGive() == 1 &&
          envoys.GetTokensReceived(5, 0) == 2 && envoys.GetSuzerain(5) == 1,
          "double the projection to six for both museums, preserving the earlier tie and all balances");
    check(pay() && !influence.GetTokensToGive() && envoys.GetTokensReceived(5, 0) == 3 &&
          envoys.GetSuzerain(5) == 1, "actual payment compares city majorities even for a founder");

    influence.SetTokensToGive(1);
    home.faith.SetMajorityReligion(1);
    check(grant() == FixedPoint{75 + 58}, "a strict lead before duplication adds 75 to both museum benefits");
    const auto changes = target.GetSuzerainChangedCount();
    std::vector<std::tuple<int, int, int>> receipts;
    envoys.signals.game = [&](int from, int to, int delta, int previous, bool levy) {
        check(from == 0 && to == 5 && delta == 1 && !levy && influence.GetTokensToGive() == 1 &&
              target.faith->suzerain == envoys.GetSuzerain(5), "control updates before dispatch and spending");
        receipts.emplace_back(envoys.GetTokensReceived(to, from), previous, envoys.GetSuzerain(to));
    };
    check(pay() && receipts == decltype(receipts){{4, 1, -1}, {5, -1, 0}} && !influence.GetTokensToGive() &&
          target.GetSuzerainChangedCount() == changes + 2 && envoys.GetMaxTokensReceived(5, 0) == 5,
          "religious token breaks control before the ordinary token wins it for one paid order");
    envoys.signals.game = {};
    check(!pay() && duplicate->Remove(subject, 0) && !influence.GetDuplicateTokensWhenSameReligion() &&
          grant() == FixedPoint{58} && envoys.GetTokensReceived(5, 0) == 5 && envoys.GetSuzerain(5) == 0,
          "an empty balance still projects the next threshold with no takeover bonus");
    check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
          "influence scoring and supplied orders preserve gameplay RNG");
    owner.roster->manager.upkeep = nullptr;
}

void diplomaticDefense() {
    using GameCore::FixedPoint;
    using GameCore::AI::Control::ControlPriority;
    Fixture f;
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.game = &f.game;
    f.config.slots[0].SetAsHuman();
    Roster roster{f.source};
    GameCore::AI::CityManager manager{roster};
    roster.city_manager = &manager;
    auto& ai = owner.GetDiplomaticAI();
    ai.Initialize(&owner);
    auto& grants = roster.grants;
    grants.max_melee = 24;
    auto& guard = grants.units.try_emplace(first, GameCore::Unit::Instance{0, 0, first}).first->second;
    auto& move = grants.movement.units[first];
    move.owner = 0;
    move.domain = 2;
    guard.health.combat = move.combat = 20;
    guard.health.damage = 25;
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{f.map, formation, grants.movement.units, 0, 0};
    std::vector<const Movement::Unit*> occupants{&move};
    placement.occupants = [&](PlotCoord position, int) -> Movement::Occupants {
        if (position == center) return occupants;
        return {};
    };
    placement.delayed_death = [](const auto&) { return false; };
    int bonuses[]{0};
    CityRangeAttack::DistrictStrength strength{f.grants, placement, {}, bonuses};
    manager.district_strength = &strength;
    auto& a = f.create();
    auto& b = f.create(0, {20, 8});
    GameCore::Player::Districts districts{{}, {}};
    PlotYield::DistrictState firstState{0, true}, secondState{0, true};
    DistrictWork home{firstState, f.map.GetPlotIndex(a.GetLocation())};
    DistrictWork away{secondState, f.map.GetPlotIndex(b.GetLocation())};
    GameCore::District::Combat homeCombat{200}, awayCombat{200};
    home.defenses = &homeCombat;
    away.defenses = &awayCombat;
    GameCore::City::Districts homeSites{districts, f.plots, {&home}};
    GameCore::City::Districts awaySites{districts, f.plots, {&away}};
    a.queue.effects.districts = &homeSites;
    b.queue.effects.districts = &awaySites;
    const auto activate = [&] { ai.DoTurnActivate(ControlPriority{3}, true); };
    ai.DoTurnActivate(ControlPriority{2}, true);
    ai.DoTurnActivate(ControlPriority{3}, false);
    check(!ai.GetMinimalForceStrengthToWatch().raw && !ai.GetMinimalForceStrengthToWorry().raw,
          "defense scan waits for priority three and first activation");
    activate();
    check(ai.GetMinimalForceStrengthToWatch() == FixedPoint{14} &&
          ai.GetMinimalForceStrengthToWorry().raw == 17 * 256 + 128,
          "human maintenance retains the wounded garrison's fractional Q8 defense");
    homeCombat.hit_points = 0;
    activate();
    check(ai.GetMinimalForceStrengthToWatch() == FixedPoint{14} &&
          ai.GetMinimalForceStrengthToWorry() == FixedPoint{14}, "initial zero is an unset minimum");
    grants.max_melee = 8;
    activate();
    check(ai.GetMinimalForceStrengthToWatch() == FixedPoint{-2} && !ai.GetMinimalForceStrengthToWorry().raw,
          "negative militia lowers watch while worry starts at zero each turn");
    a.queue.effects.districts = b.queue.effects.districts = nullptr;
    activate();
    check(!ai.GetMinimalForceStrengthToWatch().raw && !ai.GetMinimalForceStrengthToWorry().raw,
          "missing city centers reset both thresholds");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void freeCityDefenseActivation() {
    using GameCore::FixedPoint;
    auto fixture = std::make_unique<Fixture>();
    auto& f = *fixture;
    auto* previous = GameCore::Context::Globals::GetContext();
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::GlobalParameters parameters;
    auto* oldParameters = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    GameCore::AI::GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    f.config.slots[0].level = init::free_cities;
    f.config.slots[0].SetAsAI();
    f.game.lists.alive = f.game.lists.ever_alive = f.game.lists.free = {0};
    f.game.lists.majors.clear();

    f.game.allocation = f.config.participants = {0};
    f.game.player_to_index[0] = 0;
    f.game.grants = &f.grants;
    auto& owner = f.game.players[0];
    owner.Construct(f.game, 0);
    owner.ever_alive = owner.initialized = true;
    auto& turn = f.game.turn_state(0);
    turn.major = false;
    turn.valid = turn.alive = true;
    GameCore::Map::Player::Visibility::Manager visibility{f.game};
    f.game.visibility = &visibility;
    visibility.Initialize(44, 26, true, false);
    visibility.InitializePlayer(0);
    global.m_valueHorizons = {50, 100, 200, 50};
    global.Initialize();
    {
        Roster roster{f.source};
        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Economic{100}, {}};
        PlayerUpkeep upkeep{f.techs, roster.grants.techs, roster.grants.treasury, f.culture,
                            roster.grants.culture, influence, resources};
        roster.manager.upkeep = &upkeep;
        owner.InitializeAiSystems();
        auto& control = owner.GetAiControlManager();
        auto& ai = owner.GetDiplomaticAI();
        check(control.IsInitialized() && ai.GetPlayer() == &owner && !owner.GetCityManager()->district_strength &&
              !owner.external_targets, "Free Cities startup has no external strength or target services");
        auto& city = f.create();
        city.yields.emplace(city.city, city.citizens, city.queue, f.plots, city.plot_state);
        city.EditCityBuildAI().yields = &*city.yields;
        GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
        Wonders::World terrain{builder};
        std::array<ZoningDefinition, 1> types{};
        types[0].hit_points = 200;
        f.defs.districts = {{PlotYield::city_center}};
        DistrictConstruction::World sites{terrain, types};
        GameCore::Player::Districts districts{types, {0}};
        GameCore::City::Districts production{districts, f.plots, {}};
        DistrictConstruction::Construction placement{sites, city};
        placement.Bind(production);
        const auto plot = f.map.GetPlotIndex(center);
        auto& tile = f.plots.plots.at(plot);
        tile.owner = 0;
        tile.city_id = city.key.id;
        visibility.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, plot, 1);
        check(city.queue.PostCreateDistrict(0, plot, false) && city.GetDistrict() &&
              city.GetDistrict()->defenses->hit_points == 200, "constructed Free Cities city center");
        auto& units = roster.grants;
        city.identity.original_owner = 1;
        f.grants.State(1).max_melee = 24;
        f.grants.types = {{.combat = 20}};
        auto& guard = units.units.try_emplace(first, 0, 0, first).first->second;
        guard.operations.location = center;
        auto& move = units.movement.units[first];
        move.owner = 0;
        move.domain = 2;
        guard.health.combat = move.combat = 20;
        guard.health.damage = 25;
        f.grants.occupants.AddUnit({PlayerTypes(0), first, ComponentID::UNIT}, center, 0, f.map);
        GameCore::AI::Targets targets;
        owner.external_targets = &targets;
        GameCore::Formation::Instance formation;
        GameCore::Rules::Players::Shared::Instance rules{f.map, formation, units.movement.units, 0, 0};
        GameCore::Formation::Movement pool{{false, true}};
        pool.Initialize(f.map);
        std::vector<Movement::Plot> plots(f.map.GetPlotCount());
        for (unsigned i = 0; i < plots.size(); ++i) {
            plots[i].location = f.map.GetPlotXY(i);
            plots[i].terrain_cost = 1;
        }
        GameCore::Game::DiplomaticRelations relations{2};
        owner.EditUnitPlanning().bindUnit = [&](auto& planner, auto& unit) {
            planner.bindPlacement(unit, f.grants, rules, plots);
            planner.bindCombat(relations, sites);
            planner.bindSearch(pool, visibility.GetVisibility(0), {1, 2, 1, 2});
        };
        control.InitializePostLoad();
        const auto seed = f.gameplay.GetSeed();
        const auto draws = f.gameplay.GetCallCount();
        control.DoTurnActivate(true, f.gameplay);
        check(ai.GetMinimalForceStrengthToWatch().raw == 17 * 256 + 128 &&
              ai.GetMinimalForceStrengthToWorry() == ai.GetMinimalForceStrengthToWatch(),
              "Free Cities first activation samples the wounded guard on the city plot");
        guard.operations.delayed_death = true;
        control.DoTurnActivate(false, f.gameplay);
        check(ai.GetMinimalForceStrengthToWatch().raw == 17 * 256 + 128, "reactivation keeps the first sample");
        control.DoTurnActivate(true, f.gameplay);
        check(ai.GetMinimalForceStrengthToWatch() == FixedPoint{14} &&
              ai.GetMinimalForceStrengthToWorry() == FixedPoint{14} &&
              f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == draws,
              "next activation drops the dying defender and uses militia without draws");
        owner.Destroy();
    }
    global.Uninitialize();
    GameCore::Context::Globals::ms_pkParameters = oldParameters;
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void diplomaticValues() {
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    using GameCore::PlayerTypes;
    using GameCore::PseudoYieldTypes;
    using GameCore::FixedPoint;
    Fixture f;
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto& owner = f.game.players[0];
    f.game.turn_state(0).valid = true;
    owner.id = 0;
    owner.game = &f.game;
    owner.ever_alive = true;
    f.config.slots[0].level = Religion::minor_level;
    f.config.slots[0].SetAsAI();
    f.game.players[1].id = 1;
    f.game.players[5].id = 5;
    auto weight = std::make_unique<def::PseudoYield>();
    weight->SetPseudoYieldType("PSEUDOYIELD_DIPLOMATIC_BONUS");
    weight->SetDefaultValue(1.0f);
    weight->SetCollectionIndex(0);
    const_cast<def::PseudoYieldCollection&>(rows::GetPseudoYieldDefinitions()).push_back(std::move(weight));
    auto& levels = const_cast<def::CivilizationLevelCollection&>(rows::GetCivilizationLevelDefinitions());
    auto& states = const_cast<def::DiplomaticStateCollection&>(rows::GetDiplomaticStateDefinitions());
    auto minor = std::make_unique<def::CivilizationLevel>();
    minor->m_CivilizationLevelTypeHash = Religion::minor_level;
    def::DiplomaticStartState start[2];
    const auto link = [&](int i, Hash opponent, int bonus) {
        auto level = std::make_unique<def::CivilizationLevel>();
        level->m_CivilizationLevelTypeHash = opponent;
        start[i].SetOpponentCivLevelReference(level.get());
        levels.push_back(std::move(level));
        auto row = std::make_unique<def::DiplomaticState>();
        row->SetStateType(i ? "COLD" : "WARM");
        row->SetCollectionIndex(i);
        row->SetDiplomaticYieldBonus(bonus);
        start[i].SetDiplomaticStateReference(row.get());
        states.push_back(std::move(row));
        minor->m_DiplomaticStartCollection.push_back(&start[i]);
    };
    link(0, init::major, 33);
    link(1, init::free_cities, -100);
    const auto* minorLevel = minor.get();
    levels.push_back(std::move(minor));
    GameCore::AI::GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    auto denounce = std::make_unique<def::DiplomaticAction>();
    denounce->SetCollectionIndex(0);
    denounce->SetDiplomaticActionType("DIPLOACTION_DENOUNCE");
    const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions()).push_back(std::move(denounce));
    f.game.players[1].game = &f.game;
    f.game.players[6].id = 6;
    const auto seed = f.gameplay.GetSeed();
    const auto calls = f.gameplay.GetCallCount();
    using GameCore::AI::DiplomaticActions;
    using GameCore::AI::ActionList;
    def::DiplomaticAction actions[5];
    def::DiplomaticStateAction links[6];
    auto& warm = *states.m_Definitions[0];
    auto& cold = *states.m_Definitions[1];
    for (int i = 0; i < 5; ++i) {
        actions[i].SetCollectionIndex(i);
        links[i].SetDiplomaticActionReference(&actions[i]);
        links[i].SetIsAiAllowed(i != 3);
    }
    links[1].SetTransitionStateReference(&cold);
    for (int i : {4, 3, 2, 1, 2, 5}) warm.m_ValidActions.push_back(&links[i]);
    warm.m_ValidActions.push_back(nullptr);
    cold.m_ValidActions.push_back(&links[0]);
    cold.m_TransitionActionCollection.push_back(&links[1]);
    auto& transitions = const_cast<def::DiplomaticStateTransitionCollection&>(
        rows::GetDiplomaticStateTransitionDefinitions());
    auto transition = std::make_unique<def::DiplomaticStateTransition>();
    transition->SetCollectionIndex(0);
    transition->SetTransitionState("COLD");
    transition->SetTransitionStateReference(&cold);
    transition->SetRequireTransitionMax(5);
    transition->SetRequireTransitionMin(4);
    transition->SetAllowTransitionMin(5);
    transition->SetThrottleTurns(3);
    transition->SetOnTransitionAction("OnWarDeclared");
    warm.m_TransitionsOut.push_back(transition.get());
    transitions.push_back(std::move(transition));

    auto& triggers = const_cast<def::DiplomaticTriggerCollection&>(rows::GetDiplomaticTriggerDefinitions());
    auto& rules = const_cast<def::DiplomaticTriggeredTransitionCollection&>(
        rows::GetDiplomaticTriggeredTransitionDefinitions());
    const auto* majorLevel = start[0].GetOpponentCivLevelReference();
    const auto addTrigger = [&](int index, const def::CivilizationLevel* from, const def::CivilizationLevel* to,
                                const def::DiplomaticState* required, const def::DiplomaticState* target) {
        auto trigger = std::make_unique<def::DiplomaticTrigger>();
        trigger->SetCollectionIndex(index);
        trigger->SetTriggerType(index ? "MAKE_PEACE" : "GO_TO_WAR");
        if (required) {
            def::DiplomaticStateReferenceCollection filter;
            filter.push_back(required);
            trigger->SetRequiredStateCollection(std::move(filter));
        }
        auto rule = std::make_unique<def::DiplomaticTriggeredTransition>();
        rule->SetCivLevelReference(from);
        rule->SetOpponentCivLevelReference(to);
        rule->SetTriggerReference(trigger.get());
        rule->SetTransitionState(target->GetStateType());
        rule->SetTransitionStateReference(target);
        triggers.push_back(std::move(trigger));
        rules.push_back(std::move(rule));
    };
    // Each rejected rule would mask the real transition if its filter were omitted.
    addTrigger(0, majorLevel, majorLevel, nullptr, &warm);
    addTrigger(0, minorLevel, minorLevel, nullptr, &warm);
    addTrigger(0, minorLevel, majorLevel, &cold, &warm);
    addTrigger(0, minorLevel, majorLevel, &warm, &cold);
    addTrigger(0, minorLevel, majorLevel, nullptr, &warm);
    addTrigger(1, minorLevel, majorLevel, nullptr, &warm);
    addTrigger(4, minorLevel, majorLevel, &warm, &cold);
    addTrigger(5, minorLevel, majorLevel, &cold, &warm);
    addTrigger(6, minorLevel, majorLevel, &warm, &cold);
    addTrigger(7, minorLevel, majorLevel, &cold, &warm);
    GameCore::AI::TriggeredTransition triggered;
    check(triggered.Next() == -1 && triggered.Trigger() == GameCore::AI::DiplomaticTriggers{-1},
          "invalid trigger before setup");
    triggered.Initialize(rules.At(3));
    auto copied = triggered;
    triggered.Initialize(rules.At(5));
    auto moved = std::move(copied);
    copied = triggered;
    triggered = std::move(moved);
    check(triggered.Next() == 1 && triggered.Trigger() == GameCore::AI::DiplomaticTriggers{0} &&
          copied.Next() == 0, "trigger copies retain independent destinations");
    constexpr PlayerTypes major{1}, free{5}, none{-1};
    constexpr PseudoYieldTypes yield{0};
    auto actionJob = std::make_unique<GameCore::AI::ActionEvalVector>();
    actionJob->Initialize(64);
    check(!actionJob->IsReady() && actionJob->end() - actionJob->begin() == 64 &&
          !(*actionJob)[63].IsInitialized() && std::as_const(*actionJob)[63].GetOpponent() == none,
          "fresh inline handlers are inactive through the last opponent slot");
    actionJob->Execute(0);
    check(actionJob->IsReady(), "empty diplomatic action pass still completes");
    actionJob->ResetTurn();
    check(!actionJob->IsReady() && actionJob->end() - actionJob->begin() == 64,
          "new turn reopens the job without dropping handlers");
    actionJob->Execute(0);
    (*actionJob)[0].Uninitialize();
    actionJob->Uninitialize();
    check(!actionJob->IsReady() && actionJob->begin() == actionJob->end(), "release action slots and result");
    auto statesByOpponent = std::make_unique<GameCore::AI::StateVector>();
    statesByOpponent->Initialize(64);
    auto& state = (*statesByOpponent)[63];
    check(statesByOpponent->end() - statesByOpponent->begin() == 64 &&
          state.GetOpponent() == none && !state.IsValid() && !state.GetDiplomaticBonus().raw,
          "fresh inline opponent states");
    state.Initialize(PlayerTypes{0}, major, true);
    check(state.HasChangedState() && state.GetOpponent() == major && !state.IsValid() &&
          state.GetDiplomaticBonus().raw == 84 && std::string_view(state.GetStateName()) == "WARM",
          "level match stores truncated percent before activation");
    const auto& allowed = state.GetAllowedActions();
    const auto& responses = state.GetResponseActions();
    check(allowed == ActionList{DiplomaticActions{2}, DiplomaticActions{2}, DiplomaticActions{4}} &&
          responses == ActionList{DiplomaticActions{1}, DiplomaticActions{3}},
          "sort actions, preserve duplicates, skip unresolved links and separate transition responses");
    state.Activate(true);
    statesByOpponent->ResetTurn();
    statesByOpponent->Execute(0);
    state.Initialize(PlayerTypes{0}, free, false);
    check(!state.HasChangedState() && state.GetStateIndex() == 0 && !state.GetDiplomaticBonus().raw,
          "second change suppressed after resetting the bonus");
    state.Initialize(PlayerTypes{0}, free, false);
    check(std::as_const(*statesByOpponent)[63].GetDiplomaticBonus() == FixedPoint{-1},
          "next initialization can change the state");
    check(allowed == ActionList{DiplomaticActions{0}} && responses.empty(),
          "borrowed lists reflect replacement, including clearing responses");
    GameCore::AI::DiplomaticState movedState{std::move(state)};
    check(state.GetOpponent() == none && allowed.empty() && movedState.GetOpponent() == free &&
          movedState.GetAllowedActions() == ActionList{DiplomaticActions{0}}, "move constructs from a clean state");
    state.Initialize(PlayerTypes{0}, major, true);
    state = std::move(movedState);
    check(movedState.GetOpponent() == major && movedState.GetResponseActions().size() == 2 &&
          state.GetOpponent() == free && state.GetDiplomaticBonus() == FixedPoint{-1}, "assignment exchanges state lists");
    GameCore::AI::StateVector destination;
    destination.Initialize(1);
    destination = std::move(*statesByOpponent);
    check(destination.size() == 64 && destination[63].GetOpponent() == free &&
          statesByOpponent->size() == 64 && state.GetOpponent() == none, "inline move leaves default source slots");
    statesByOpponent->Uninitialize();
    check(statesByOpponent->begin() == statesByOpponent->end(), "release all live slots");
    statesByOpponent->Initialize(64);
    check((*statesByOpponent)[63].GetStateIndex() == -1, "reuse starts with clean state");
    GameCore::AI::GrandStrategic strategy;
    strategy.bind(owner);
    auto& ai = f.world.diplomacy.at(0);
    const auto normalized = [&](PlayerTypes opponent) {
        return f.defs.NormalizePseudoYields(FixedPoint{1}, yield, &owner, opponent).raw;
    };
    {
        Roster roster{f.source};
        owner.InitializeAiSystems();
        check(f.game.GetSignals().players_met.Empty(), "inactive global AI has no diplomacy listener");
        global.Initialize();
        check(global.IsInitialized() && !f.game.GetSignals().war_declared.Empty() &&
              !f.game.GetSignals().player_denounced.Empty(), "global mayhem listeners precede diplomacy");
        check(global.indices.diplomacy.DIPLO_STATE_AWARE == GameCore::AI::DiplomaticStates{-1} &&
              global.indices.diplomacy.DIPLO_STATE_MINOR_MINOR_WAR == GameCore::AI::DiplomaticStates{-1},
              "unavailable states do not borrow another definition's index");
        owner.InitializeAiSystems();
        check(&owner.GetDiplomaticAI() == &ai && &std::as_const(owner).GetDiplomaticAI() == &ai &&
              ai.GetPlayerId() == PlayerTypes{0} && ai.GetDiplomaticStateIndex(free) == 1 &&
              std::string_view(ai.GetDiplomaticState(major)) == "WARM" && normalized(major) == 256,
              "roster shares game diplomatic states, initially inactive");
        ai.OnHasMet(&f.game.players[1], &f.game.players[5]);
        check(!ai.PseudoYieldBonus(yield, major).raw, "unrelated contact ignored");
        const auto& handlers = ai.GetDiploActionEvaluators();
        const auto& handler = handlers[1];
        constexpr DiplomaticActions action{0};
        constexpr GameCore::AI::DealDirection direction{0};
        const auto cost = [&](const auto& slot) { return slot.Cost(action, nullptr, nullptr, direction); };
        const auto worth = [&](const auto& slot) { return slot.Desirability(action, nullptr, nullptr, direction); };
        check(!handler.IsInitialized() && !cost(handler).raw && !worth(handler).raw &&
              ai.GetThreatRanking(major) == 1 && !ai.GetTrustValue(major).raw,
              "inactive contact has no action values and tied threats rank first");
        actionJob->Initialize(64);
        auto& separate = (*actionJob)[1];
        separate.Execute(0);
        separate.Initialize(PlayerTypes{0}, major);
        check(cost(separate) == FixedPoint{1000} && !worth(separate).raw, "initial action cache defaults");
        separate.ChangeCost(action, FixedPoint::FromRaw(-1));
        separate.ChangeDesirability(action, FixedPoint::FromRaw(17));
        separate.ChangeCost(DiplomaticActions{-1}, FixedPoint{7});
        separate.ChangeDesirability(DiplomaticActions{1}, FixedPoint{7});
        separate.Initialize(PlayerTypes{0}, major);
        check(cost(separate).raw == 255999 && worth(separate).raw == 17,
              "initializing a live handler preserves Q8 cache entries");
        separate.ClearAction(action);
        check(!cost(separate).raw && !worth(separate).raw, "clear resets both cached values");
        separate.Uninitialize();
        separate.Initialize(PlayerTypes{0}, major);
        check(cost(separate) == FixedPoint{1000}, "initializing after teardown restores defaults");
        GameCore::Player::Congress congress;
        GameCore::Player::Stats stats{roster.grants.treasury, congress};
        roster.grants.statistics = &stats;
        stats.history.military = 47;
        ai.AdjustTrustValue(major, FixedPoint{-10});
        f.game.GetSignals().players_met.Emit(1, 0);
        check(handler.IsInitialized() && handler.GetOpponent() == major && !handlers.IsReady() &&
              cost(handler) == FixedPoint{10} && !worth(handler).raw && handler.GetAllianceValue().raw == -1000 &&
              handler.GetWarValue() == FixedPoint{-9999} && handler.GetWarCost() == FixedPoint{47},
              "major-initiated contact computes the minor's values and denouncement cache before the turn job");
        stats.history.military = 83;
        ai.AdjustTrustValue(major, FixedPoint{-100});
        f.game.GetSignals().players_met.Emit(0, 1);
        f.game.GetSignals().players_met.Emit(1, 0);
        check(handler.GetWarCost() == FixedPoint{47} && handler.GetAllianceValue().raw == -1000,
              "repeat meetings in either order preserve the first pass");
        owner.GetSignals().changed_diplomatic_state.Emit(-1, 0, 1);
        owner.GetSignals().changed_diplomatic_state.Emit(1, 1, -1);
        check(handler.GetWarCost() == FixedPoint{47}, "invalid player and cleared state skip evaluation");
        owner.GetSignals().changed_diplomatic_state.Emit(1, 0, 0);
        check(handler.GetWarCost() == FixedPoint{83} && !handlers.IsReady(),
              "even an unchanged nonnegative state refreshes one handler without completing the job");
        actionJob->Execute(3);
        check(actionJob->IsReady() && separate.GetAllianceValue() == FixedPoint{-20} && separate.GetWarCost() == FixedPoint{83} &&
              cost(separate) == FixedPoint{10}, "explicit pass recomputes values and clamps trust");
        GameCore::AI::ActionEvalVector movedActions;
        movedActions = std::move(*actionJob);
        check(movedActions.IsReady() && movedActions[1].GetOpponent() == major && cost(movedActions[1]) == FixedPoint{10} &&
              actionJob->IsReady() && !separate.IsInitialized(), "job move transfers cached actions and copies readiness");
        actionJob->Uninitialize();
        roster.grants.statistics = nullptr;
        f.game.GetSignals().players_met.Emit(0, 5);
        f.game.GetSignals().players_met.Emit(6, 0);
        check(!handlers[5].IsInitialized() && !handlers[6].IsInitialized() && !handlers[2].IsInitialized() &&
              f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
              "barbarian, Free Cities and unrelated contacts leave action slots and RNG untouched");
        check(ai.PseudoYieldBonus(yield, major).raw == 84 && normalized(major) == 340 &&
              !ai.PseudoYieldBonus(yield, none).raw && !ai.PseudoYieldBonus(yield, PlayerTypes{64}).raw &&
              !ai.PseudoYieldBonus(PseudoYieldTypes{1}, major).raw && normalized(none) == 256,
              "first contact activates only the matching opponent and yield");
        check(normalized(free) == 0, "equal opposing terms cancel");

        GameCore::AI::DiplomaticTransition candidate;
        check(!candidate.RunTransitionScript() && !candidate.MustTransition() && !candidate.WantsTransition() &&
              candidate.GetStateIndex() == -1 && candidate.GetTransitionIndex() == -1,
              "invalid transition and no script owner");
        candidate.Initialize(0, ActionList{DiplomaticActions{2}, DiplomaticActions{4}});
        candidate.Setup(&ai, major, FixedPoint::FromRaw(5 * 256 - 1));
        candidate.EvaluateTransition();
        check(!candidate.MustTransition() && !candidate.TransitionScore().raw,
              "required maximum takes precedence and allowed minimum blocks scoring");
        candidate.Setup(&ai, major, FixedPoint{5});
        candidate.EvaluateTransition();
        auto saved = candidate;
        check(saved.GetStateIndex() == 1 && saved.GetTransitionIndex() == 0 &&
              saved.MustTransition() && saved.RunTransitionScript(), "copied transition at inclusive threshold");
        f.config.slots[0].SetAsHuman();
        check(!saved.RunTransitionScript(), "bound transition script excluded for human");
        auto& rule = *transitions.m_Definitions[0];
        rule.SetOnTransitionAction(nullptr);
        rule.SetAllowTransitionCheck("ReadyForWar");
        candidate.Initialize(0, {});
        candidate.EvaluateTransition();
        check(!candidate.MustTransition() && candidate.RunTransitionScript() && saved.MustTransition(),
              "condition veto, absent script and independent cached state");
        f.config.slots[0].SetAsAI();
        candidate = saved;
        candidate.Setup(&ai, none, FixedPoint{0});
        candidate.EvaluateTransition();
        check(candidate.MustTransition() && !candidate.WantsTransition(), "invalid opponent only clears score");
        rule.SetAllowTransitionCheck(nullptr);
        rule.SetOnTransitionAction("OnWarDeclared");

        if (!owner.player_signals) owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        GameCore::Player::Diplomacy diplomacy;
        diplomacy.m_pPlayer = &owner;
        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Economic{100}, {}};
        PlayerUpkeep upkeep{f.techs, roster.grants.techs, roster.grants.treasury, f.culture, roster.grants.culture,
                            influence, resources};
        roster.manager.upkeep = &upkeep;
        upkeep.diplomacy = &diplomacy;
        candidate.Setup(&ai, major, FixedPoint{5});
        rule.SetAllowTransitionCheck("AtWar");
        candidate.Initialize(0, {});
        candidate.EvaluateTransition();
        check(!candidate.MustTransition(), "peace vetoes war condition");
        diplomacy.at_war[1] = true;
        candidate.EvaluateTransition();
        check(candidate.MustTransition(), "war condition reads current bilateral relation");
        rule.SetAllowTransitionCheck("AtPeace");
        candidate.Initialize(0, {});
        candidate.EvaluateTransition();
        check(!candidate.MustTransition(), "peace condition rejects at war");
        diplomacy.at_war[1] = false;
        candidate.EvaluateTransition();
        check(candidate.MustTransition(), "peace condition accepts after war");
        rule.SetAllowTransitionCheck("HasMaxInfluence");
        candidate.Initialize(0, {});
        candidate.EvaluateTransition();
        check(!candidate.MustTransition(), "a major without a suzerain fails the minor influence condition");
        rule.SetAllowTransitionCheck("NotMaxInfluence");
        candidate.Initialize(0, {});
        candidate.EvaluateTransition();
        check(candidate.MustTransition(), "the inverse influence condition accepts the same opponent");
        rule.SetAllowTransitionCheck(nullptr);
        roster.manager.upkeep = nullptr;
        std::vector<std::tuple<int, int, int>> events;
        auto observer = owner.GetSignals().changed_diplomatic_state.SubscribeHandle(
            [&](int opponent, int previous, int next) {
                check(diplomacy.GetDiplomaticState(PlayerTypes{opponent}) == GameCore::AI::DiplomaticStates{next},
                      "state visible to player diplomacy before dispatch");
                events.emplace_back(opponent, previous, next);
            });
        auto& signals = f.game.GetSignals();
        signals.war_declared.Emit(1, 5, 0, false);
        signals.player_denounced.Emit(&owner, &f.game.players[1]);
        signals.denounce_ended.Emit(&f.game.players[1], &owner);
        check(events.empty() && ai.GetDiplomaticStateIndex(major) == 0, "ignore unrelated or absent triggers");
        signals.war_declared.Emit(1, 0, 0, false);
        check(events.size() == 1 && events[0] == std::tuple{1, 0, 1} && normalized(major) == 0,
              "defender selects first eligible war trigger and replaces cached bonus");
        signals.peace_declared.Emit(0, 1);
        signals.peace_declared.Emit(1, 0);
        check(events.size() == 2 && events[1] == std::tuple{1, 1, 0} && normalized(major) == 340,
              "peace restores state, self-transition suppresses repeat dispatch");
        check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
              "diplomatic setup, evaluation and event transitions consume no gameplay RNG");
        signals.friendship_declared.Emit(&f.game.players[1], &owner);
        signals.friendship_ended.Emit(&owner, &f.game.players[1]);
        signals.alliance_declared.Emit(&owner, &f.game.players[1], 0);
        signals.alliance_ended.Emit(&f.game.players[1], &owner, 0);
        signals.player_introduced.Emit(&owner, 0);
        check(events.size() == 6 && events[2] == events[0] && events[3] == events[1] &&
              events[4] == events[0] && events[5] == events[1], "friendship and alliance dispatch in either role");
        destination[63].Activate(true);
        destination[63].Uninitialize(&ai);
        check(destination[63].IsValid() && destination[63].GetOpponent() == none &&
              destination[63].GetStateIndex() == -1 && destination[63].GetAllowedActions().empty() &&
              !destination[63].HasChangedState(), "reset clears relationship data but retains active byte");
        observer.Unsubscribe();
        strategy.pseudoYieldAdjustments().assign(1, FixedPoint::FromRaw(-1));
        check(normalized(free) == 25 && normalized(major) == 339, "strict sign reversal and strategic addition");
        states.m_Definitions[0]->SetDiplomaticYieldBonus(50);
        check(normalized(major) == 339, "active state retains cached bonus");
    }
    auto& espionage = global.GetEspionageManager().GetEspionageAi(PlayerTypes{0});
    check(espionage.GetOwner() == PlayerTypes{0} &&
          !owner.GetSignals().turn_activate.Empty() &&
          owner.GetSignals().start_new_turn.GetSubscriptionCount() == 2,
          "player introduction binds espionage independently of the diplomacy roster");
    espionage.Uninitialize();
    check(!owner.m_pkDiplomaticAi && !ai.GetPlayer() && !ai.PseudoYieldBonus(yield, major).raw && normalized(major) == 255 &&
          f.game.GetSignals().players_met.Empty() && !f.game.GetSignals().war_declared.Empty() &&
          f.game.GetSignals().peace_declared.Empty() && !f.game.GetSignals().player_denounced.Empty() &&
          f.game.GetSignals().denounce_ended.Empty() && f.game.GetSignals().player_revived.Empty() &&
          owner.GetSignals().changed_diplomatic_state.Empty() && owner.GetSignals().turn_activate.Empty() &&
          owner.GetSignals().start_new_turn.GetSubscriptionCount() == 1 &&
          owner.GetSignals().off_turn_processing.GetSubscriptionCount() == 1,
          "roster teardown preserves global mayhem and player Governor listeners");
    {
        Roster roster{f.source};
        owner.InitializeAiSystems();
        check(normalized(major) == 255, "fresh roster starts inactive");
        f.game.GetSignals().players_met.Emit(0, 1);
        check(normalized(major) == 383 && ai.GetDiploActionEvaluators()[1].IsInitialized() &&
              !ai.GetDiploActionEvaluators()[1].GetAllianceValue().raw,
              "minor-initiated meeting uses fresh definitions and trust");
    }
    {
        f.config.slots[0].level = init::barbarian;
        Roster roster{f.source};
        owner.InitializeAiSystems();
        check(ai.GetPlayer() == &owner && ai.GetPlayerId() == PlayerTypes{0} && ai.GetDiplomaticStateIndex(major) == -1 &&
              f.game.GetSignals().players_met.Empty() && !f.game.GetSignals().war_declared.Empty(),
              "barbarian initializes slots but skips contact and transition subscriptions");
    }
    {
        f.config.slots[0].level = init::free_cities;
        owner.ever_alive = false;
        Roster roster{f.source};
        owner.InitializeAiSystems();
        check(owner.GetSignals().off_turn_processing.GetSubscriptionCount() == 1, "inactive Free Cities register Governors without diplomacy");
        owner.ever_alive = true;
        owner.InitializeAiSystems();
        owner.InitializeAiSystems();
        check(owner.GetSignals().off_turn_processing.GetSubscriptionCount() == 2 &&
              owner.GetSignals().start_new_turn.GetSubscriptionCount() == 2 &&
              owner.GetSignals().start_new_turn.Dispatch(GameCore::AI::Control::ControlPriority{-1}) &&
              !ai.HasAnalyzedDiplomaticRelations(), "Free Cities subscribe once and request work on reset");

        f.game.GetSignals().players_met.Emit(1, 0);
        check(ai.GetDiploActionEvaluators()[1].IsInitialized(),
              "Free Cities as owner still evaluates the ordinary opponent");

        GameCore::Game::DiplomaticRelations world{4};
        GameCore::Diplomacy::Manager sessions;
        Contact::Manager contacts{f.game, world, sessions, 0};
        Deals::Context deals;
        Diplomacy::WarContext wars{deals};
        Diplomacy::ProposalEffects proposals{wars};
        Diplomacy::DiplomacyState diplomacy{contacts, proposals};
        f.game.player_lifecycle.diplomacy = &diplomacy;
        f.game.lists.majors = {2, 1};
        std::array<GameCore::Player::Diplomacy, 4> players;
        for (int id : {0, 1, 2}) {
            auto& person = f.game.players[id];
            person.game = &f.game;
            person.id = id;
            players[id].player = id;
            world.players[id] = &players[id];
            if (id == 0) continue;
            // Supply incoming scores without running major turn logic.
            person.m_pkDiplomaticAi = &f.world.diplomacy[id];
            person.GetDiplomaticAI().Initialize(&person);
            person.GetDiplomaticAI().AdjustDiplomaticScore(FixedPoint{3}, PlayerTypes{0},
                                                           GameCore::DiplomaticVisibilityTypes{1});
            world.SetHasMet(0, id, 1);
        }
        ai.AnalyzeDiplomaticPartners();
        check(!ai.WantsToBefriend(major), "unknown scores cannot nominate a trader partner");
        players[0].EditVisibilityLevels()[1] = players[0].EditVisibilityLevels()[2] = GameCore::DiplomaticVisibilityTypes(1);
        ai.DoTurnActivate(GameCore::AI::Control::ControlPriority{2}, true);
        ai.DoTurnActivate(GameCore::AI::Control::ControlPriority{3}, false);
        check(!ai.WantsToBefriend(PlayerTypes{2}), "partner list waits for the first priority-three activation");
        owner.GetSignals().turn_activate.Emit(3, true);
        check(ai.WantsToBefriend(PlayerTypes{2}) && !ai.WantsToBefriend(major),
              "equal positive incoming scores keep the first alive major");
        players[2].denounced_turn[0] = 1;
        ai.AnalyzeDiplomaticPartners();
        check(ai.WantsToBefriend(major), "an incoming denouncement frees the next eligible slot");
        f.turns.turn = 39;
        world.alliance_limit = 30;
        world.SetHasDeclaredFriendship(0, 1, true, 11);
        ai.AnalyzeDiplomaticPartners();
        check(!ai.WantsToBefriend(major), "unexpired friendship exhausts the partner budget");
        world.SetHasDeclaredFriendship(0, 1, true, 10);
        ai.AnalyzeDiplomaticPartners();
        check(ai.WantsToBefriend(major), "friend expiring next turn qualifies at the inclusive cutoff");
        players[2].denounced_turn[0] = -1;
        players[0].EditVisibilityLevels()[2] = GameCore::DiplomaticVisibilityTypes(0);
        ai.AnalyzeDiplomaticPartners();
        check(!ai.WantsToBefriend(major), "a nonpositive final budget clears the best candidate");
        auto& ally = f.game.players[1];
        auto& enemy = f.game.players[2];
        auto& barbarian = f.game.players[3];
        barbarian.id = players[3].player = 3;
        f.config.slots[3].level = init::barbarian;
        world.players[3] = &players[3];
        ally.ever_alive = enemy.ever_alive = true;
        ally.GetDiplomaticAI().InitializeLists(&ally);
        enemy.GetDiplomaticAI().InitializeLists(&enemy);
        ai.InitializeLists(&owner);
        ai.InitializeLists(&owner);
        f.game.lists.alive = {0, 2, 3, 1};
        world.SetHasMet(0, 3, 1);
        world.pairs.at(world.index(0, 2)).met = players[0].met[2] = players[2].met[0] = false;
        auto& slots = ai.EditDiploActionEvaluators();
        slots[1].Uninitialize();
        f.game.GetSignals().player_revived.Emit(&enemy);
        check(!slots[1].IsInitialized() && !slots[2].IsInitialized(), "unmet revival ignores both contacts");
        f.game.GetSignals().player_revived.Emit(&ally);
        check(slots[1].IsInitialized() && ally.GetDiplomaticAI().GetDiploActionEvaluators()[0].IsInitialized() &&
              !enemy.GetDiplomaticAI().GetDiploActionEvaluators()[1].IsInitialized(),
              "reviving a met partner restores both sides only");
        slots[1].Uninitialize();
        world.SetPermanentAlliance(0, 1, 2);
        world.war_types[world.index(1, 2)] = int(Diplomacy::War::formal);
        world.war_types[world.index(1, 3)] = int(Diplomacy::War::surprise);
        Deals::Treaties treaties{world};
        deals.treaties = &treaties;
        int declarations = 0;
        wars.declared = [&](int from, int to, unsigned type, bool joint) {
            check(from == 0 && to == 2 && type == Diplomacy::War::formal && !joint &&
                  slots[1].IsInitialized() && !slots[2].IsInitialized() && world.IsAtWar(0, 2),
                  "permanent ally contact restored before forced individual war on unmet enemy");
            ++declarations;
            f.game.GetSignals().war_declared.Emit(from, to, type, joint);
            f.game.GetSignals().player_revived.Emit(&enemy);
        };
        f.game.GetSignals().player_revived.Emit(&owner);
        check(declarations == 1 && slots[2].IsInitialized() && !slots[3].IsInitialized() &&
              !world.IsAtWar(0, 3) && world.GetWarType(0, 2) == int(Diplomacy::War::formal),
              "one subscription across rebinds, nested revival sees new contact, barbarian excluded");
        for (int id : {1, 2}) {
            f.game.players[id].GetDiplomaticAI().Uninitialize();
            f.game.players[id].m_pkDiplomaticAi = nullptr;
        }
        f.game.player_lifecycle.diplomacy = nullptr;
        check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
              "diplomatic jobs and preference analysis consume no gameplay RNG");
    }
    global.Uninitialize();
    check(f.game.GetSignals().war_declared.Empty() && f.game.GetSignals().player_denounced.Empty(),
          "global teardown releases the last war and denouncement listeners");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

// Projection of gameplay.sqlite in rowid order. DIPLO_STATE_AWARE has no
// DiplomaticStateActions, but contact still visits every registered evaluator.
void stockContact() {
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    using GameCore::AI::DiplomaticActions;
    using GameCore::AI::DiplomaticContactTest;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    auto fixture = std::make_unique<Fixture>();
    auto& f = *fixture;
    auto* previous = GameCore::Context::Globals::GetContext();
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    GameCore::Game::GlobalParameters parameters;
    const auto* previousParameters = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    auto weight = std::make_unique<def::PseudoYield>();
    weight->SetPseudoYieldType("PSEUDOYIELD_DIPLOMATIC_FAVOR");
    weight->SetDefaultValue(0.7f);
    weight->SetCollectionIndex(0);
    const_cast<def::PseudoYieldCollection&>(rows::GetPseudoYieldDefinitions()).push_back(std::move(weight));
    auto& actions = const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions());
    auto& extensions = const_cast<def::DiplomaticAction_XP1Collection&>(rows::GetDiplomaticAction_XP1Definitions());
    auto& alliances = const_cast<def::AllianceCollection&>(rows::GetAllianceDefinitions());
    for (auto* name : {"ALLIANCE_RESEARCH", "ALLIANCE_CULTURAL", "ALLIANCE_ECONOMIC",
                       "ALLIANCE_MILITARY", "ALLIANCE_RELIGIOUS"}) {
        auto alliance = std::make_unique<def::Alliance>();
        alliance->SetAllianceType(name);
        alliance->SetCollectionIndex(alliances.size());
        alliances.push_back(std::move(alliance));
    }
    struct Action { const char* name; int cost = 0, warmonger = 0, alliance = -1; };
    constexpr Action stock[] = {
        {"DIPLOACTION_RESIDENT_EMBASSY", 50},
        {"DIPLOACTION_DEMAND_TRIBUTE"},
        {"DIPLOACTION_OPEN_BORDERS"},
        {"DIPLOACTION_REQUEST_ASSISTANCE"},
        {"DIPLOACTION_DENOUNCE"},
        {"DIPLOACTION_MAKE_PEACE"},
        {"DIPLOACTION_DIPLOMATIC_DELEGATION", 25},
        {"DIPLOACTION_ALLIANCE"},
        {"DIPLOACTION_DECLARE_FRIENDSHIP"},
        {"DIPLOACTION_GRANT_INFLUENCE_TOKEN"},
        {"DIPLOACTION_GIFT_UNIT"},
        {"DIPLOACTION_MILITARY_REQUEST"},
        {"DIPLOACTION_DECLARE_WAR_MINOR_CIV"},
        {"DIPLOACTION_DECLARE_SURPRISE_WAR", 0, 150},
        {"DIPLOACTION_DECLARE_FORMAL_WAR", 0, 100},
        {"DIPLOACTION_JOINT_WAR", 0, 100},
        {"DIPLOACTION_DECLARE_HOLY_WAR", 0, 50},
        {"DIPLOACTION_DECLARE_LIBERATION_WAR"},
        {"DIPLOACTION_DECLARE_RECONQUEST_WAR"},
        {"DIPLOACTION_DECLARE_PROTECTORATE_WAR"},
        {"DIPLOACTION_DECLARE_COLONIAL_WAR", 0, 50},
        {"DIPLOACTION_DECLARE_TERRITORIAL_WAR", 0, 75},
        {"DIPLOACTION_PROPOSE_TRADE"},
        {"DIPLOACTION_KEEP_PROMISE_DONT_SPY"},
        {"DIPLOACTION_KEEP_PROMISE_DONT_CONVERT"},
        {"DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS"},
        {"DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR"},
        {"DIPLOACTION_PROPOSE_PEACE_DEAL"},
        {"DIPLOACTION_VIEW_TRADE"},
        {"DIPLOACTION_VIEW_DEMAND_TRIBUTE"},
        {"DIPLOACTION_USE_NUCLEAR_WEAPON"},
        {"DIPLOACTION_LIBERATE_CITY"},
        {"DIPLOACTION_ALLIANCE_RESEARCH", 0, 0, 0},
        {"DIPLOACTION_ALLIANCE_MILITARY", 0, 0, 3},
        {"DIPLOACTION_ALLIANCE_ECONOMIC", 0, 0, 2},
        {"DIPLOACTION_ALLIANCE_CULTURAL", 0, 0, 1},
        {"DIPLOACTION_ALLIANCE_RELIGIOUS", 0, 0, 4},
        {"DIPLOACTION_RENEW_ALLIANCE"},
        {"DIPLOACTION_DECLARE_GOLDEN_AGE_WAR", 0, 25},
        {"DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION", 0, 50},
        {"DIPLOACTION_DECLARE_IDEOLOGICAL_WAR", 0, 50},
        {"DIPLOACTION_THIRD_PARTY_WAR", 0, 100},
    };
    for (const auto& row : stock) {
        auto action = std::make_unique<def::DiplomaticAction>();
        action->SetCollectionIndex(actions.size());
        action->SetDiplomaticActionType(row.name);
        action->SetCost(row.cost);
        action->SetWarmongerPercent(row.warmonger);
        if (row.alliance >= 0) {
            auto ext = std::make_unique<def::DiplomaticAction_XP1>();
            ext->SetCollectionIndex(extensions.size());
            ext->SetDiplomaticActionType(row.name);
            ext->SetAllianceReference(alliances.At(row.alliance));
            extensions.push_back(std::move(ext));
            alliances.m_Definitions[row.alliance]->m_ActionCollection.push_back(action.get());
        }
        actions.push_back(std::move(action));
    }
    auto& levels = const_cast<def::CivilizationLevelCollection&>(rows::GetCivilizationLevelDefinitions());
    auto& states = const_cast<def::DiplomaticStateCollection&>(rows::GetDiplomaticStateDefinitions());
    auto minor = std::make_unique<def::CivilizationLevel>();
    auto major = std::make_unique<def::CivilizationLevel>();
    minor->m_CivilizationLevelTypeHash = Religion::minor_level;
    major->m_CivilizationLevelTypeHash = init::major;
    using GameCore::AI::DiplomaticStates;
    constexpr const char* stockStates[] = {
        "DIPLO_STATE_ALLIED",
        "DIPLO_STATE_DECLARED_FRIEND",
        "DIPLO_STATE_FRIENDLY",
        "DIPLO_STATE_NEUTRAL",
        "DIPLO_STATE_UNFRIENDLY",
        "DIPLO_STATE_DENOUNCED",
        "DIPLO_STATE_WAR",
        "DIPLO_STATE_NO_INFLUENCE",
        "DIPLO_STATE_INFLUENTIAL",
        "DIPLO_STATE_MAX_INFLUENCE",
        "DIPLO_STATE_WAR_WITH_MINOR",
        "DIPLO_STATE_AWARE",
        "DIPLO_STATE_PATRON",
        "DIPLO_STATE_PROTECTOR",
        "DIPLO_STATE_WAR_WITH_MAJOR",
        "DIPLO_STATE_MINOR_MINOR",
        "DIPLO_STATE_MINOR_MINOR_WAR",
        "DIPLO_STATE_FREE_CITIES_NEUTRAL",
    };
    for (const auto* name : stockStates) {
        auto state = std::make_unique<def::DiplomaticState>();
        state->SetStateType(name);
        state->SetCollectionIndex(states.size());
        states.push_back(std::move(state));
    }
    // City-state to full civilization rows of DiplomaticTriggeredTransitions.
    auto& triggers = const_cast<def::DiplomaticTriggerCollection&>(rows::GetDiplomaticTriggerDefinitions());
    auto& transitions = const_cast<def::DiplomaticTriggeredTransitionCollection&>(
        rows::GetDiplomaticTriggeredTransitionDefinitions());
    for (int id : {0, 1}) {
        auto trigger = std::make_unique<def::DiplomaticTrigger>();
        trigger->SetCollectionIndex(id);
        trigger->SetTriggerType(id == 0 ? "GO_TO_WAR" : "MAKE_PEACE");
        if (id == 1) {
            def::DiplomaticStateReferenceCollection required;
            for (int index : {6, 10, 14, 16}) required.push_back(states.At(index));
            trigger->SetRequiredStateCollection(std::move(required));
        }
        auto rule = std::make_unique<def::DiplomaticTriggeredTransition>();
        rule->SetCivLevelReference(minor.get());
        rule->SetOpponentCivLevelReference(major.get());
        rule->SetTriggerReference(trigger.get());
        const auto* next = states.At(id == 0 ? 14 : 11);
        rule->SetTransitionState(next->GetStateType());
        rule->SetTransitionStateReference(next);
        triggers.push_back(std::move(trigger));
        transitions.push_back(std::move(rule));
    }
    def::DiplomaticStartState start;
    start.SetOpponentCivLevelReference(major.get());
    start.SetDiplomaticStateReference(states.At(11));
    minor->m_DiplomaticStartCollection.push_back(&start);
    levels.push_back(std::move(minor));
    levels.push_back(std::move(major));

    GameCore::AI::GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    GameCore::Game::DiplomaticRelations relations{3};
    relations.level_two = 320;
    relations.level_three = 960;
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    Diplomacy::WarContext wars{context.deal_context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState diplomacy{contacts, proposals};
    Deals::Treaties treaties{relations};
    treaties.actions = &wars;
    Deals::CityTrade trade{f.world};
    auto& deals = context.deal_context;
    deals.treaties = &treaties;
    deals.city_trade = &trade;
    deals.definitions = &f.defs;
    TreasuryInputs gold[3];
    GameCore::Player::Resources resources{Economic{100}, {}};
    GameCore::Player::Congress congress[3];
    Elimination::Captivity prison[3];
    Relics::Rules works;
    Relics::Culture culture{f.gameplay, works, 3};
    std::array<std::unique_ptr<Relics::Player>, 3> authors;
    std::array<GameCore::Player::Diplomacy, 3> players;
    f.game.player_lifecycle.diplomacy = &diplomacy;
    f.game.lists.alive = f.game.lists.ever_alive = {0, 1, 2};
    f.game.lists.majors = {1, 2};
    f.game.lists.minors = {0};
    f.game.lists.free.clear();
    f.config.slots[0].level = Religion::minor_level;
    f.turns.players[0].major = false;
    for (int id : f.game.lists.alive) {
        auto& player = f.game.players[id];
        if (!id) {
            player.Construct(f.game, id);
            player.EditWMDs().Initialize(&player);
            f.turns.players[id].alive = true;
        }
        auto& grants = f.grants.State(id);
        auto& party = deals.players.emplace(id, Deals::Player{grants.treasury, gold[id], resources}).first->second;
        party.major = id != 0;
        party.congress = &congress[id];
        congress[id].favor = id == 1 ? 3 : 0;
        party.captivity = &prison[id];
        authors[id] = std::make_unique<Relics::Player>(grants.religion, f.map, culture, std::span<Relics::Buildings>{});
        party.culture = authors[id].get();
        player.game = &f.game;
        player.id = id;
        player.ever_alive = true;
        f.turns.players[id].valid = true;
        if (id) f.config.slots[id].SetAsHuman();
        else f.config.slots[id].SetAsAI();
        players[id].player = id;
        players[id].alive_majors = {1, 2};
        players[id].m_pPlayer = &player;
        relations.players[id] = &players[id];
    }
    context.deals.Initialize();
    global.Initialize();
    const auto& indices = global.indices;
    const DiplomaticStates resolved[] = {
        indices.diplomacy.DIPLO_STATE_ALLIED,
        indices.diplomacy.DIPLO_STATE_DECLARED_FRIEND,
        indices.diplomacy.DIPLO_STATE_FRIENDLY,
        indices.diplomacy.DIPLO_STATE_NEUTRAL,
        indices.diplomacy.DIPLO_STATE_UNFRIENDLY,
        indices.diplomacy.DIPLO_STATE_DENOUNCED,
        indices.diplomacy.DIPLO_STATE_WAR,
        indices.diplomacy.DIPLO_STATE_NO_INFLUENCE,
        indices.diplomacy.DIPLO_STATE_INFLUENTIAL,
        indices.diplomacy.DIPLO_STATE_MAX_INFLUENCE,
        indices.diplomacy.DIPLO_STATE_WAR_WITH_MINOR,
        indices.diplomacy.DIPLO_STATE_AWARE,
        indices.diplomacy.DIPLO_STATE_PATRON,
        indices.diplomacy.DIPLO_STATE_PROTECTOR,
        indices.diplomacy.DIPLO_STATE_WAR_WITH_MAJOR,
        indices.diplomacy.DIPLO_STATE_MINOR_MINOR,
        indices.diplomacy.DIPLO_STATE_MINOR_MINOR_WAR,
    };
    for (int i = 0; i < 17; ++i)
        check(resolved[i] == DiplomaticStates{i}, stockStates[i]);
    check(indices.diplomacy.DIPLOACTION_VIEW_DEMAND == DiplomaticActions{29} &&
          indices.diplomacy.DIPLOACTION_DEFENSIVE_PACT == DiplomaticActions{-1} &&
          indices.diplomacy.DIPLOACTION_ALLIANCE_TEAMUP == DiplomaticActions{-1},
          "stock action alias and unavailable actions");
    global.InitializeAnalyzers();
    global.m_defaultAiDiscount = FixedPoint::FromRaw(6);
    {
        auto& owner = f.game.players[0];
        auto targets = std::make_unique<GameCore::AI::Targets>();
        owner.external_targets = targets.get();
        Roster roster{f.source};
        owner.InitializeAiSystems();
        global.InitializeAiSystems();
        check(owner.GetReligiousAI().GetOwner() == PlayerTypes{0}, "city-state owns its religious AI during contact");
        GameCore::AI::Military military;
        owner.military_ai = &military;
        auto& knowledge = targets->EditKnowledgeBase();
        knowledge.m_warKnowledge.resize(64);
        for (int id : {1, 2})
            knowledge.EditWarKnowledge(PlayerTypes{id}).Initialize(PlayerTypes{id}, GameCore::WarTypes{0}, FixedPoint{0});
        GameCore::Player::Stats stats{roster.grants.treasury, congress[0]};
        roster.grants.statistics = &stats;
        stats.history.military = 47;
        auto& ai = owner.GetDiplomaticAI();
        const auto& handlers = ai.GetDiploActionEvaluators();
        const auto seed = f.gameplay.GetSeed();
        const auto draws = f.gameplay.GetCallCount();
        const auto verify = [&](int id, int strength) {
            const auto& handler = handlers[id];
            check(handler.IsInitialized() && handler.GetOpponent() == PlayerTypes{id} &&
                  ai.GetDiplomaticStateIndex(PlayerTypes{id}) == int(indices.diplomacy.DIPLO_STATE_AWARE) &&
                  std::string_view(ai.GetDiplomaticState(PlayerTypes{id})) == "DIPLO_STATE_AWARE" &&
                  handler.GetWarCost() == FixedPoint{strength} && handler.GetWarValue() == FixedPoint{-9999} &&
                  !handler.GetAllianceValue().raw, "contact caches opponent values");
            const auto& registry = global.GetDiplomaticActionEvaluators();
            const auto& index = global.indices;
            check(!registry.IsReady(index.diplomacy.DIPLOACTION_ALLIANCE_CULTURAL, owner, f.game.players[id], true),
                  "typed alliance readiness is false even when prepared");
            for (unsigned i = 0; i < actions.size(); ++i) {
                const auto action = static_cast<DiplomaticActions>(i);
                const std::string_view name = stock[i].name;
                const bool bound = name != "DIPLOACTION_PROPOSE_PEACE_DEAL" && name != "DIPLOACTION_RENEW_ALLIANCE";
                check(DiplomaticContactTest::registered(registry, i, bound), stock[i].name);
                check(registry.MustReevaluate(action) ==
                      (action == index.diplomacy.DIPLOACTION_JOINT_WAR || action == index.diplomacy.DIPLOACTION_THIRD_PARTY_WAR),
                      "only joint and third-party wars require a fresh deal evaluation");
                const auto& other = f.game.players[id];
                const auto cost = registry.Cost(action, owner, other, &ai);
                const auto value = registry.Desirability(action, owner, other, &ai);
                check(DiplomaticContactTest::cached(handler, i, cost, value), stock[i].name);
            }
            check(DiplomaticContactTest::cached(handler, unsigned(index.diplomacy.DIPLOACTION_PROPOSE_TRADE),
                                                0, FixedPoint::FromRaw(congress[id].favor * 179 * 5)),
                  "trade cache uses the incoming congress balance and stock diplomatic favor weight");
            check(DiplomaticContactTest::cached(handler, unsigned(index.diplomacy.DIPLOACTION_DECLARE_FORMAL_WAR),
                                               0, FixedPoint{-9999 + strength}) &&
                  DiplomaticContactTest::cached(handler, unsigned(index.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR), 0, 5) &&
                  DiplomaticContactTest::cached(handler, unsigned(index.diplomacy.DIPLOACTION_THIRD_PARTY_WAR), 0, -9999),
                  "formal war includes current strength, surprise war uses rank one, no war partner is available");
        };
        check(!handlers.IsReady() && !handlers[1].IsInitialized() && !handlers[2].IsInitialized(),
              "no contacts before meeting");
        GameCore::Diplomacy::Deal::Item::Favor favor{deals};
        favor.SetPlayers(1, 0);
        favor.SetAmount(3);
        int value = -1;
        unsigned second = ~0u;
        check(ai.GetTradeDiscountValue(PlayerTypes{1}).raw == 18 &&
              ai.EvaluateDealItemConst(favor, value, second, false).raw == 2685 &&
              ai.EvaluateDealItem(favor, false).raw == 2685 &&
              value == -1 && second == ~0u && favor.GetParameters().empty(),
              "incoming favor preserves deal parameters and multiplies normalized Q8 by five");
        contacts.Meet(1, 0, nullptr, {});
        verify(1, 47);
        check(!handlers.IsReady() && !handlers[2].IsInitialized(), "one contact leaves score recalculation open");
        stats.history.military = 83;
        contacts.Meet(0, 2, nullptr, {});
        verify(2, 83);
        contacts.Meet(0, 1, nullptr, {});
        f.game.GetSignals().players_met.Emit(0, 1);
        check(handlers[1].GetWarCost() == FixedPoint{47} && !handlers.IsReady(),
              "already active contact ignores repeats and retains earlier strength");
        owner.GetSignals().turn_activate.Emit(3, true);
        check(handlers.IsReady() && handlers[1].GetWarCost() == FixedPoint{83} &&
              handlers[2].GetWarCost() == FixedPoint{83}, "first activation refreshes both and closes the score gate");
        check(owner.GetSignals().start_new_turn.Dispatch(GameCore::AI::Control::ControlPriority{-1}) &&
              !handlers.IsReady() && handlers[1].IsInitialized() && handlers[2].IsInitialized(),
              "turn reset reopens score calculation and preserves contacts");
        auto& signals = f.game.GetSignals();
        signals.war_declared.Emit(1, 2, 0, false);
        check(ai.GetDiplomaticStateIndex(PlayerTypes{1}) == int(indices.diplomacy.DIPLO_STATE_AWARE),
              "war elsewhere leaves city-state awareness unchanged");
        signals.war_declared.Emit(1, 0, 0, false);
        check(ai.GetDiplomaticStateIndex(PlayerTypes{1}) == int(indices.diplomacy.DIPLO_STATE_WAR_WITH_MAJOR) &&
              ai.GetDiplomaticStateIndex(PlayerTypes{2}) == int(indices.diplomacy.DIPLO_STATE_AWARE),
              "city-state war trigger selects the declaring major only");
        signals.peace_declared.Emit(0, 1);
        check(ai.GetDiplomaticStateIndex(PlayerTypes{1}) == int(indices.diplomacy.DIPLO_STATE_AWARE),
              "peace restores the city-state start state");
        check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == draws,
              "contact evaluation and activation preserve gameplay RNG");
        auto& humanHandler = ai.EditDiploActionEvaluators()[1];
        auto& aiHandler = ai.EditDiploActionEvaluators()[2];
        auto& other = f.game.players[2];
        other.m_pkDiplomaticAi = &f.world.diplomacy.at(2);
        other.GetDiplomaticAI().Initialize(&other);
        auto& reverse = other.GetDiplomaticAI().EditDiploActionEvaluators()[0];
        reverse.Initialize(PlayerTypes{2}, PlayerTypes{0});
        f.config.slots[2].SetAsAI();
        const auto research = DiplomaticActions{32};
        const auto militaryAction = DiplomaticActions{33};
        const auto cultural = DiplomaticActions{35};
        const auto peak = FixedPoint::FromRaw(1025);
        const auto lower = FixedPoint::FromRaw(800);
        for (auto* slot : {&humanHandler, &aiHandler, &reverse}) {
            for (unsigned i = 32; i <= 36; ++i) slot->ClearAction(static_cast<DiplomaticActions>(i));
            slot->ChangeCost(research, FixedPoint{-1});
        }
        alliances.m_Definitions[0]->m_ActionCollection.push_back(nullptr);
        ai.AdjustAllianceCosts();
        check(DiplomaticContactTest::cached(humanHandler, 32, -1, 0), "no positive maximum leaves costs alone");
        for (auto* slot : {&humanHandler, &aiHandler}) {
            slot->ChangeDesirability(research, peak);
            slot->ChangeDesirability(cultural, peak);
            slot->ChangeCost(cultural, FixedPoint{-2});
            slot->ChangeDesirability(militaryAction, lower);
        }
        reverse.ChangeCost(militaryAction, lower + FixedPoint::FromRaw(1));
        reverse.ChangeCost(cultural, peak);
        ai.AdjustAllianceCosts();
        check(DiplomaticContactTest::cached(humanHandler, 32, -1, peak) &&
              DiplomaticContactTest::cached(humanHandler, 35, 50, peak) &&
              DiplomaticContactTest::cached(humanHandler, 33, FixedPoint::FromRaw(225), FixedPoint::FromRaw(575)),
              "first positive maximum exempt, tied negative cost becomes fifty, fractional gap preserved");
        check(DiplomaticContactTest::cached(aiHandler, 33, FixedPoint::FromRaw(225), 0) &&
              DiplomaticContactTest::cached(aiHandler, 35, 50, peak) &&
              DiplomaticContactTest::cached(aiHandler, 34, peak, -peak),
              "reverse AI cost must strictly exceed the original value to cancel adjusted desirability");
        check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == draws,
              "both alliance passes preserve gameplay RNG");
        {
            namespace Deal = GameCore::Diplomacy::Deal;
            using Deal::Item::Gold;
            using Deal::Item::Favor;
            using Deal::Item::Captive;
            const PlayerTypes any{-1}, self{0}, partner{1};
            using Deal::Item::Agreements;
            Agreements alliance(deals);
            alliance.SetPlayers(1, 0);
            alliance.SetDuration(30);
            alliance.SetAgreementType(Agreements::alliance);
            alliance.SetValueType({3, alliances.At(1)->GetAllianceTypeHash()});
            check(ai.EvaluateDealItem(alliance, false).raw == 512,
                  "single-action alliance halves the incoming cultural score in Q8");
            alliance.SetPlayers(0, 1);
            check(ai.EvaluateDealItem(alliance, false) == -25,
                  "outgoing alliance halves the cultural action cost");
            auto goldRow = std::make_unique<def::Yield>();
            goldRow->SetYieldType("YIELD_GOLD");
            goldRow->SetCollectionIndex(0);
            goldRow->SetDefaultValue(1.0f);
            const_cast<def::YieldCollection&>(rows::GetYieldDefinitions()).push_back(std::move(goldRow));
            auto& treasury = deals.players.at(0).treasury;
            const int cash = treasury.GetGoldBalance();
            treasury.SetGoldBalance(80 * 256);
            Deal::Instance offer(deals, 0, 1);
            auto change = ai.GetGoldToBalance(self, partner, offer, FixedPoint::FromRaw(-2688), false, false);
            check(change.size() == 1 && change[0]->GetAmount() == 11 && change[0]->GetFromPlayer() == 0 &&
                  !change[0]->GetDeal() && !offer.GetItemCount(), "Q8 half gold rounds up without editing the proposal");
            const auto emergency = ai.GetGoldToBalance(self, partner, offer, -81, false, true);
            check(ai.GetGoldToBalance(self, partner, offer, -81, false, false).empty() &&
                  emergency.size() == 1 && emergency.front()->GetAmount() == 80,
                  "insufficient gold rejects except for an emergency");
            deals.gold_duration = true;
            const auto originalDiscount = std::exchange(global.m_defaultAiDiscount, FixedPoint{3});
            gold[0].beliefs_q8 = 3 * 256;
            treasury.CalculateGoldYieldExcludingTrade(gold[0]);
            auto small = ai.GetGoldToBalance(self, partner, offer, -5, false, false);
            check(small.size() == 2 && small[0]->GetAmount() == 5 && !small[1]->GetAmount() &&
                  small[1]->GetDuration() == 30, "five points suppress timed gold and retain both candidates");
            auto large = ai.GetGoldToBalance(self, partner, offer, -100, false, false);
            check(large.size() == 2 && large[1]->GetAmount() == 3 && large[0]->GetAmount() > 0 &&
                  (ai.EvaluateDealItem(*large[0], false) + ai.EvaluateDealItem(*large[1], false) + 100).Abs().raw <= 128,
                  "price the stream before rounding residual cash");
            deals.gold_duration = false;
            global.m_defaultAiDiscount = originalDiscount;
            gold[0].beliefs_q8 = 0;
            treasury.CalculateGoldYieldExcludingTrade(gold[0]);
            auto* timed = offer.AddItem(Gold::type);
            timed->SetPlayers(0, 1);
            timed->SetAmount(1000);
            timed->SetDuration(30);
            auto* incoming = offer.AddItem(Favor::type);
            incoming->SetPlayers(1, 0);
            incoming->SetAmount(3);
            eastl::vector<int> invalid{7};
            using Desire = GameCore::AI::TradeItemDesirability;
            check(ai.EvaluateDealItemDesirability(*timed) == Desire::FORBIDDEN &&
                  ai.EvaluateDealItemDesirability(*incoming) == Desire::DESIRED &&
                  ai.EvaluateDealItemDesirability(alliance) == Desire::POOR,
                  "forbidden stream, incoming favor and outgoing agreement");
            Gold lump(deals);
            lump.SetPlayers(1, 0);
            lump.SetAmount(10);
            check(ai.EvaluateDealItemDesirability(lump) == Desire::NEUTRAL, "incoming cash at default weight");
            lump.SetAmount(0);
            check(ai.EvaluateDealItemDesirability(lump) == Desire::DISFAVORED, "zero baseline becomes one");
            check(ai.GetDiplomaticModifiers(partner).empty(), "no active modifier objects");
            check(ai.EvaluateDeal(offer, &invalid).raw == AICities::invalid_value && invalid.size() == 2 &&
                  invalid.back() == 0 && ai.EvaluateDeal(offer, nullptr).raw == AICities::invalid_value + 2685,
                  "invalid indices append and only a requested report overrides the total");
            check(!ai.TryBuildDeal(offer, 0, 0, false, any, true) && offer.GetItemCount() == 2 &&
                  offer.GetItems().front().get() == incoming && offer.GetItems().back()->GetAmount() == 10 &&
                  ai.EvaluateDeal(offer, nullptr).raw == 125, "failed final tolerance leaves replacement gold in the deal");
            offer.ClearItems();

            ::Types::Vector<GameCore::AI::TradeItem, ::Types::LinearAlloc::Default<1, 0>> requests;
            {
                Messages::Manager transport;
                transport.Initialize();
                GameCore::Exports::Context messages{transport, f.turns, context};
                DealMessages::Bind(messages, sessions, context.deals);
                sessions.players[0].alive = sessions.players[0].ai = true;
                sessions.players[1].alive = true;
                sessions.players[1].ai = false;
                const auto oldAllowed = std::exchange(sessions.deals_enabled, false);
                using Action = DealMessages::Action;
                std::vector<int> responses;
                auto subscription = f.game.GetSignals().deal_offered.SubscribeHandle(
                    [&](const auto* a, const auto* b, int response, const auto& terms) {
                        check(a == &owner && b == &f.game.players[1] && terms.GetItemCount() == 1,
                              "offer signal identifies the working deal");
                        responses.push_back(response);
                    });
                Deal::Instance proposal(deals, 1, 0);
                auto* payment = proposal.AddItem(Gold::type);
                payment->SetPlayers(1, 0);
                payment->SetAmount(5);
                payment->SetUnacceptable(true);
                const auto process = [&](Action action, bool evaluating = false) {
                    return Action(sessions.ProcessDeal(int(action), 1, 0, proposal, evaluating, context.deals));
                };
                check(process(Action::rejected_permanent) == Action::closed &&
                      ai.IsItemExcluded(partner, Gold::type, payment->GetSubType()), "remember rejected term");
                payment->SetUnacceptable(false);
                check(process(Action::proposed) == Action::accepted &&
                      !ai.IsItemExcluded(partner, Gold::type, payment->GetSubType()), "accept and clear exclusion");
                payment->SetPlayers(0, 1);
                check(process(Action::adjusted) == Action::rejected &&
                      process(Action::inspect) == Action::rejected && process(Action::adjusted, true) == Action::rejected &&
                      responses == std::vector<int>{8, 1, 2}, "minus five rejects and silent evaluations skip signals");
                payment->SetAmount(4);
                check(process(Action::adjusted) == Action::accepted, "adjusted offer above minus five");
                {
                    CityTransfer::Player demander{f.world, 1};
                    Roster partnerRoster{demander};
                    GameCore::Player::Stats militaryStats{partnerRoster.grants.treasury, congress[1]};
                    militaryStats.history.military = 900;
                    partnerRoster.grants.statistics = &militaryStats;
                    proposal.SetIsDemand(true);
                    check(process(Action::demanded) == Action::rejected,
                          "a military lead alone cannot compel an immediate payment");
                    proposal.SetIsDemand(false);
                    partnerRoster.grants.statistics = nullptr;
                }
                payment->SetAmount(1000);
                payment->SetDuration(30);
                proposal.SetIsGift(true);
                auto* outgoing = context.deals.GetWorkingDeal(Deals::Direction::outgoing, 0, 1);
                check(process(Action::equalize) == Action::rejected && outgoing->HasUnacceptableItems() &&
                      !outgoing->IsGift(), "invalid equalization marks the copied item and clears the gift flag");
                payment->SetAmount(4);
                payment->SetDuration(0);
                proposal.SetIsGift(false);
                sessions.deals_enabled = oldAllowed;
                check(process(Action::adjusted) == Action::accepted && sessions.HasPendingDealBetween(0, 1),
                      "legal response reaches the session manager");
                const auto trust = ai.GetTrustValue(partner);
                const int partnerCash = deals.players.at(1).treasury.GetGoldBalance();
                deals.enacted(1, 2, proposal);
                deals.war_expiration(0, 1, *payment);
                check(ai.GetTrustValue(partner) == trust, "unrelated deals and initiating war do not affect trust");
                check(process(Action::accepted) == Action::closed && treasury.GetGoldBalance() == 76 * 256 &&
                      ai.GetTrustValue(partner) == trust + 2, "enact working proposal and increase participant trust");
                deals.war_expiration(1, 0, *payment);
                check(ai.GetTrustValue(partner) == trust - 8, "reneging partner loses ten trust");
                ai.AdjustTrustValue(partner, 8);
                treasury.SetGoldBalance(80 * 256);
                deals.players.at(1).treasury.SetGoldBalance(partnerCash);
                deals.messages = nullptr;
            }
            Deal::Instance foreign(deals, 1, 2);
            check(!ai.CanBuildDeal(foreign, 30, requests, 0, true, any, false) && requests.empty(),
                  "a nonparticipant cannot build even emergency deals");
            congress[1].favor = 8;
            ai.SetExcludedItem(1, Favor::type, 0);
            ai.SetExcludedItem(2, Favor::type, 0);
            ai.SetExcludedItem(1, Favor::type, 0);
            check(!ai.CanBuildDeal(offer, 30, requests, 0, false, any, false) && requests.empty(),
                  "exclusion suppresses the only qualifying request");
            ai.ClearExcludedItem(partner, Favor::type, 0);
            check(!ai.IsItemExcluded(partner, Favor::type, 0) && ai.IsItemExcluded(PlayerTypes{2}, Favor::type, 0),
                  "erase all exact matches and preserve another opponent");
            ai.ClearExcludedItem(PlayerTypes{2}, Favor::type, 0);
            check(ai.CanBuildDeal(offer, 30, requests, 0, false, any, false) &&
                  requests.size() == 1 && requests[0].ItemType == Favor::type &&
                  requests[0].OtherPlayer == partner && requests[0].GameTurn == f.game.GetCurrentGameTurn() &&
                  offer.GetItemCount() == 2 && offer.GetItems()[0]->GetDeal() == &offer &&
                  offer.GetItems()[0]->GetAmount() == 8 && offer.GetItems()[1]->GetAmount() == 28 &&
                  ai.EvaluateDeal(offer, nullptr).raw == -8, "request solver and rounded outgoing cash");
            offer.ClearItems();
            check(ai.TryBuildDeal(offer, 30, 0, false, any, false), "unrestricted success stores requests");
            offer.ClearItems();
            check(!ai.TryBuildDeal(offer, 30, 0, false, any, false), "stored request blocks repetition");
            ai.ClearRequestedItems();
            congress[1].favor = 3;

            auto& spy = prison[0].spies.emplace_back();
            spy.m_eOwningPlayer = partner;
            spy.m_iNameIndex = 31;
            spy.m_iLevel = 1;
            auto& expensive = prison[0].spies.emplace_back();
            expensive.m_eOwningPlayer = partner;
            expensive.m_iNameIndex = 32;
            expensive.m_iLevel = 2;
            check(ai.TryBuildDeal(offer, 100, 100, false, partner, false) && offer.GetItemCount() == 1 &&
                  offer.GetItems()[0]->GetType() == Captive::type && offer.GetItems()[0]->GetFromPlayer() == 0 &&
                  ai.EvaluateDeal(offer, nullptr) == -100, "weighted solver selects captive within budget");
            offer.ClearItems();
            check(ai.TryBuildDeal(offer, 200, 200, false, partner, false) && offer.GetItemCount() == 1 &&
                  offer.GetItems()[0]->GetValueType().AsInt() == 32 && ai.EvaluateDeal(offer, nullptr) == -200,
                  "larger budget chooses the more valuable captive from the same inventory");
            offer.ClearItems();
            prison[0].spies.clear();
            treasury.SetGoldBalance(cash);
            check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == draws, "deal building consumes no draws");
        }
        other.GetDiplomaticAI().Uninitialize();
        other.m_pkDiplomaticAi = nullptr;
        ai.Uninitialize();
        owner.military_ai = nullptr;
        owner.EditWMDs().Uninitialize();
        roster.grants.statistics = nullptr;
        owner.external_targets = nullptr;
    }
    global.Uninitialize();
    context.deals.Uninitialize();
    deals.players.clear();
    deals.treaties = nullptr;
    deals.city_trade = nullptr;
    deals.definitions = nullptr;
    GameCore::Context::Globals::ms_pkParameters = previousParameters;
    f.game.player_lifecycle.diplomacy = nullptr;
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void influenceModifiers() {
    using namespace GameCore::AI;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    using GameCore::Utilities::MakeHash;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    Fixture f;
    Test::DefinitionContext context(f.game);
    f.config.slots[5].level = Religion::minor_level;
    f.game.lists.alive = f.game.lists.ever_alive = {0, 1, 5};
    f.game.lists.majors = {0, 1};
    f.game.lists.minors = {5};
    f.game.lists.free.clear();
    auto& capital = f.create(0, center, true);
    auto& minorCapital = f.create(5, {20, 8}, true);
    check(capital.IsCapital() && minorCapital.IsCapital(), "both capitals founded");
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "influence catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    context.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE Leaders(LeaderType, InheritFrom);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE TraitModifiers(TraitType, ModifierId);
        CREATE TABLE Types(Type PRIMARY KEY, Hash);
        CREATE TABLE DynamicModifiers(ModifierType, CollectionType, EffectType);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
        CREATE TABLE Difficulties(DifficultyType);
        CREATE TABLE AllowedMoves(AllowedMoveType);
        CREATE TABLE Alliances(AllianceType);
        CREATE TABLE DiplomaticActions(DiplomaticActionType);
        CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
        CREATE TABLE AiFavoredItems(ListType, Item, Favored BOOLEAN, Value, StringVal, TooltipString);
        INSERT INTO DiplomaticActions(rowid,DiplomaticActionType) VALUES
            (12,'DIPLOACTION_GRANT_INFLUENCE_TOKEN'),(16,'DIPLOACTION_DECLARE_SURPRISE_WAR');
        INSERT INTO AiLists VALUES ('MinorCivDiplomacy','MINOR_CIV_DEFAULT_TRAIT','DiplomaticActions',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems VALUES ('MinorCivDiplomacy','DIPLOACTION_DECLARE_SURPRISE_WAR',0,0,NULL,NULL);
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_CULTURAL','LEADER_MINOR_CIV_DEFAULT');
        INSERT INTO Leaders VALUES ('LEADER_MINOR_CIV_MOHENJO_DARO','LEADER_MINOR_CIV_CULTURAL');
        INSERT INTO LeaderTraits VALUES
            ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT'),
            ('LEADER_MINOR_CIV_MOHENJO_DARO','MINOR_CIV_MOHENJO_DARO_TRAIT'),
            ('LEADER_MINOR_CIV_CULTURAL','MINOR_CIV_CULTURAL_TRAIT');
        INSERT INTO TraitModifiers VALUES
            ('MINOR_CIV_MOHENJO_DARO_TRAIT','MINOR_CIV_MOHENJO_DARO_UNIQUE_INFLUENCE_BONUS'),
            ('MINOR_CIV_CULTURAL_TRAIT','MINOR_CIV_CULTURAL_SMALL_INFLUENCE_BONUS'),
            ('MINOR_CIV_CULTURAL_TRAIT','MINOR_CIV_CULTURAL_MEDIUM_INFLUENCE_BONUS'),
            ('MINOR_CIV_CULTURAL_TRAIT','MINOR_CIV_CULTURAL_LARGE_INFLUENCE_BONUS'),
            ('MINOR_CIV_CULTURAL_TRAIT','MINOR_CIV_CULTURAL_LARGE_INFLUENCE_BONUS_ARTIFACT');
    )", nullptr, nullptr, nullptr), "influence trait inheritance");

    auto& actions = const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions());
    for (const auto& [id, name] : {std::pair{12, "DIPLOACTION_GRANT_INFLUENCE_TOKEN"},
                                   {16, "DIPLOACTION_DECLARE_SURPRISE_WAR"}}) {
        auto action = std::make_unique<def::DiplomaticAction>();
        action->SetDatabaseRowId(id);
        action->SetCollectionIndex(actions.size());
        action->SetDiplomaticActionType(name);
        actions.push_back(std::move(action));
    }
    GlobalAi global;
    Test::BehaviorTreeGame active(&global);

    // Frozen gameplay.sqlite, Mohenjo-Daro and the inherited cultural envoy rows.
    auto leader = std::make_unique<def::Leader>();
    leader->SetCollectionIndex(0);
    leader->SetLeaderType("LEADER_MINOR_CIV_MOHENJO_DARO");
    f.config.slots[5].leader = leader->GetTypeHash();
    const_cast<def::LeaderCollection&>(rows::GetLeaderDefinitions()).push_back(std::move(leader));
    auto yield = std::make_unique<def::Yield>();
    yield->SetCollectionIndex(0);
    yield->SetYieldType("YIELD_CULTURE");
    yield->SetDefaultValue(1);
    const_cast<def::YieldCollection&>(rows::GetYieldDefinitions()).push_back(std::move(yield));
    auto production = std::make_unique<def::Yield>();
    production->SetCollectionIndex(1);
    production->SetYieldType("YIELD_PRODUCTION");
    production->SetDefaultValue(1);
    const_cast<def::YieldCollection&>(rows::GetYieldDefinitions()).push_back(std::move(production));
    auto& buildings = const_cast<def::BuildingCollection&>(rows::GetBuildingDefinitions());
    for (auto name : {"BUILDING_AMPHITHEATER", "BUILDING_MUSEUM_ART", "BUILDING_MUSEUM_ARTIFACT", "BUILDING_WORKSHOP"}) {
        auto row = std::make_unique<def::Building>();
        row->SetCollectionIndex(buildings.GetCount());
        row->SetBuildingType(name);
        buildings.push_back(std::move(row));
    }
    capital.buildings.entries.assign(4, {});
    using Tags = GameCore::Tag::Repository;
    constexpr auto tokens = "REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS";
    constexpr auto suzerain = "REQUIREMENT_PLAYER_IS_SUZERAIN";
    const Tags::TypeRow types[]{{tokens, MakeHash(tokens), "KIND_REQUIREMENT"},
                                {suzerain, MakeHash(suzerain), "KIND_REQUIREMENT"}};
    const std::string vocab[]{"TAG_REQUIREMENT"};
    const Tags::TagRow tags[]{{"INFLUENCE_REQUIREMENT", "TAG_REQUIREMENT"}};
    const Tags::Link links[]{{tokens, "INFLUENCE_REQUIREMENT"}, {suzerain, "INFLUENCE_REQUIREMENT"}};
    context.context.m_pkTags = std::make_unique<Tags>(Tags::Construct(types, vocab, tags, links));

    GameEffects::ObjectPool objects;
    Modifiers::EffectBindings bindings;
    constexpr auto attach = "MODIFIER_ALL_PLAYERS_ATTACH_MODIFIER";
    constexpr auto capitalYield = "MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_CITY_YIELD_CHANGE";
    constexpr auto buildingYield = "MODIFIER_PLAYER_CITIES_ADJUST_BUILDING_YIELD_CHANGE";
    constexpr auto housing = "MODIFIER_PLAYER_GRANT_CITIES_FRESHWATER_HOUSING_BONUS";
    const auto dynamic = [&](const char* type, const char* collection, const char* effect) {
        auto c = std::make_shared<Modifiers::CollectionFactory>();
        c->type = MakeHash(collection);
        bindings.modifiers.collections.push_back(c);
        auto e = std::make_shared<Modifiers::EffectFactory>();
        e->type = MakeHash(effect);
        bindings.modifiers.effects.push_back(e);
        auto& connection = context.context.m_pGameplayDatabase;
        for (auto name : {type, collection, effect}) {
            std::unique_ptr<Database::IDatabaseQuery1> insert(connection->Query("INSERT INTO Types VALUES (?, ?)", -1));
            check(insert && insert->Bind(1, name, false) && insert->Bind(2, int(MakeHash(name))), "bind influence type");
            insert->Step();
        }
        std::unique_ptr<Database::IDatabaseQuery1> insert(connection->Query("INSERT INTO DynamicModifiers VALUES (?, ?, ?)", -1));
        check(insert && insert->Bind(1, type, false) && insert->Bind(2, collection, false) && insert->Bind(3, effect, false),
              "bind dynamic influence modifier");
        insert->Step();
    };
    dynamic(attach, "COLLECTION_ALL_PLAYERS", "EFFECT_ATTACH_MODIFIER");
    dynamic(capitalYield, "COLLECTION_PLAYER_CAPITAL_CITY", "EFFECT_ADJUST_CITY_YIELD_CHANGE");
    dynamic(buildingYield, "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_BUILDING_YIELD_CHANGE");
    dynamic(housing, "COLLECTION_OWNER", "EFFECT_ADJUST_CITIES_FRESHWATER_HOUSING_BONUS");
    constexpr auto capitalProduction = "MODIFIER_PLAYER_CAPITAL_CITY_ADJUST_BUILDING_PRODUCTION";
    constexpr auto districtProduction = "MODIFIER_PLAYER_CITIES_ADJUST_DISTRICT_PRODUCTION_CHANGE";
    dynamic(capitalProduction, "COLLECTION_PLAYER_CAPITAL_CITY", "EFFECT_ADJUST_CITY_PRODUCTION_BUILDING");
    dynamic(districtProduction, "COLLECTION_PLAYER_CITIES", "EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT");
    GameEffects::Instance effects(objects, std::move(bindings));
    active.game.effects = &effects;
    auto& requirements = effects.GetRequirementSystem();
    const auto leaf = [&](std::string id, const char* type, int minimum = 0) {
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(type));
        if (minimum) row->arguments.emplace_back("MinimumTokens", std::to_string(minimum), "ARGTYPE_IDENTITY", "", "");
        requirements.AddRequirementDefinition(row);
        return id;
    };
    const auto set = [&](const std::string& id, std::vector<std::string> members) {
        requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::move(members), id, MakeHash("REQUIREMENTSET_TEST_ALL")));
    };
    const auto peace = leaf("REQUIRES_PLAYER_AT_PEACE", "REQUIREMENT_PLAYER_IS_AT_PEACE");
    for (const auto& [size, count] : {std::pair{"SMALL", 1}, {"MEDIUM", 3}, {"LARGE", 6}}) {
        const std::string id = std::string("PLAYER_HAS_") + size + "_INFLUENCE";
        set(id, {leaf("REQUIRES_" + id, tokens, count), peace});
    }
    set("PLAYER_IS_SUZERAIN", {peace, leaf("REQUIRES_PLAYER_IS_SUZERAIN", suzerain),
        leaf("REQUIRES_PLAYER_IS_SUZERAIN_BONUS_ENABLED", "REQUIREMENT_PLAYER_IS_SUZERAIN_BONUS_ENABLED")});
    const auto modifier = [&](const char* id, const char* type, const char* subject,
                              std::initializer_list<std::pair<const char*, const char*>> arguments) {
        auto row = std::make_shared<GameEffects::SimpleModifierDefinition>();
        row->id = id;
        row->type = MakeHash(type);
        row->subject_set = subject;
        for (const auto& [key, value] : arguments)
            row->arguments.emplace_back(key, value, "ARGTYPE_IDENTITY", "", "");
        effects.GetModifierSystem().AddModifierDefinition(row);
    };
    const auto bonus = [&](const char* id, const char* subject, const char* nested, const char* building) {
        modifier(id, attach, subject, {{"ModifierId", nested}});
        if (building)
            modifier(nested, buildingYield, "", {{"YieldType", "YIELD_CULTURE"}, {"BuildingType", building},
                                                 {"Amount", "2"}, {"CityStatesOnly", "1"}});
        else modifier(nested, capitalYield, "", {{"YieldType", "YIELD_CULTURE"}, {"Amount", "2"}});
    };
    bonus("MINOR_CIV_CULTURAL_SMALL_INFLUENCE_BONUS", "PLAYER_HAS_SMALL_INFLUENCE",
          "MINOR_CIV_CULTURAL_YIELD_FOR_CAPITAL", nullptr);
    bonus("MINOR_CIV_CULTURAL_MEDIUM_INFLUENCE_BONUS", "PLAYER_HAS_MEDIUM_INFLUENCE",
          "MINOR_CIV_CULTURAL_YIELD_FOR_AMPHITHEATER", "BUILDING_AMPHITHEATER");
    bonus("MINOR_CIV_CULTURAL_LARGE_INFLUENCE_BONUS", "PLAYER_HAS_LARGE_INFLUENCE",
          "MINOR_CIV_CULTURAL_YIELD_FOR_ART", "BUILDING_MUSEUM_ART");
    bonus("MINOR_CIV_CULTURAL_LARGE_INFLUENCE_BONUS_ARTIFACT", "PLAYER_HAS_LARGE_INFLUENCE",
          "MINOR_CIV_CULTURAL_YIELD_FOR_ARTIFACT", "BUILDING_MUSEUM_ARTIFACT");
    constexpr auto freshWater = "MINOR_CIV_MOHENJO_DARO_CITIES_FRESHWATER_HOUSING_BONUS";
    modifier("MINOR_CIV_MOHENJO_DARO_UNIQUE_INFLUENCE_BONUS", attach, "PLAYER_IS_SUZERAIN", {{"ModifierId", freshWater}});
    modifier(freshWater, housing, "", {{"HasBonus", "1"}});

    // Industrial trait rows are valued separately from the cultural leader above.
    constexpr auto small = "MINOR_CIV_INDUSTRIAL_SMALL_INFLUENCE_BONUS_BUILDING";
    constexpr auto medium = "MINOR_CIV_INDUSTRIAL_MEDIUM_INFLUENCE_BONUS_DISTRICT";
    constexpr auto forCapital = "MINOR_CIV_INDUSTRIAL_BUILDING_PRODUCTION_FOR_CAPITAL";
    constexpr auto forWorkshop = "MINOR_CIV_INDUSTRIAL_DISTRICT_PRODUCTION_FOR_WORKSHOP";
    auto workshop = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_CITY_HAS_WORKSHOP", MakeHash("REQUIREMENT_CITY_HAS_BUILDING"));
    workshop->arguments.emplace_back("BuildingType", "BUILDING_WORKSHOP");
    requirements.AddRequirementDefinition(workshop);
    set("BUILDING_IS_WORKSHOP", {"REQUIRES_CITY_HAS_WORKSHOP"});
    modifier(small, attach, "PLAYER_HAS_SMALL_INFLUENCE", {{"ModifierId", forCapital}});
    modifier(medium, attach, "PLAYER_HAS_MEDIUM_INFLUENCE", {{"ModifierId", forWorkshop}});
    modifier(forCapital, capitalProduction, "", {{"Amount", "2"}});
    modifier(forWorkshop, districtProduction, "BUILDING_IS_WORKSHOP", {{"Amount", "2"}});

    global.Initialize();
    global.m_valueHorizons = {10, 30, 50, 20};
    global.m_defaultAiDiscount = 0;
    GameCore::Game::DiplomaticRelations relations{6};
    std::array<GameCore::Player::Diplomacy, 6> diplomacy;
    std::array<GameCore::Player::Influence, 6> influence;
    std::array<DismissalCommands::Player, 6> levy;
    Influence::EnvoyOrders envoys{relations};
    envoys.alive = f.game.lists.alive;
    envoys.religions = &f.religions;
    for (int id : envoys.alive) {
        auto& player = f.game.players[id];
        player.id = id;
        player.game = &f.game;
        player.ever_alive = true;
        f.turns.players[id].valid = true;
        f.turns.players[id].major = id != 5;
        f.config.slots[id].level = id == 5 ? Religion::minor_level : init::major;
        if (id == 5) {
            f.config.slots[id].SetAsAI();
        } else {
            // Slot zero in this subset is the city-state leader.
            f.config.slots[id].leader = init::none;
            f.config.slots[id].SetAsHuman();
        }
        diplomacy[id].player = id;
        relations.players[id] = &diplomacy[id];
        levy[id].level = Influence::CivilizationLevel{id != 5, id == 5};
        envoys.players.emplace(id, Influence::EnvoyPlayer{influence[id], levy[id],
            id == 5 ? Influence::Kind::minor : Influence::Kind::major});
    }
    f.game.GetSignals().envoys = &envoys;
    auto& owner = f.game.players[0];
    auto& other = f.game.players[5];
    Roster roster{f.source};
    CityTransfer::Player recipient{f.world, 5};
    Roster minor{recipient};
    envoys.players.at(0).faith = owner.EditReligion();
    envoys.players.at(5).faith = other.EditReligion();
    envoys.players.at(5).capital = &minorCapital.faith;
    owner.GetDiplomaticAI().Initialize(&owner);
    other.GetDiplomaticAI().Initialize(&other);
    check(other.GetDiplomaticAI().GetActionDesirability(global.indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR) ==
              DiplomaticPreference::DISFAVORED &&
          other.GetDiplomaticAI().GetActionDesirability(global.indices.diplomacy.DIPLOACTION_GRANT_INFLUENCE_TOKEN) ==
              DiplomaticPreference::NEUTRAL, "inherited minor action preferences with loaded diplomatic handlers");
    global.InitializeAiSystems();
    check(owner.GetReligiousAI().GetOwner() == PlayerTypes{0} && other.GetReligiousAI().GetOwner() == PlayerTypes{5},
          "religious and diplomatic managers share the active player roster");
    const auto& mods = other.GetDiplomaticAI().GetInfluenceModifiers();
    check(owner.GetDiplomaticAI().GetInfluenceModifiers().empty() && mods.size() == 5 &&
          mods[3].ModifierId == "MINOR_CIV_CULTURAL_SMALL_INFLUENCE_BONUS" &&
          mods[4].SubjectRequirementHash == MakeHash("PLAYER_IS_SUZERAIN"), "ordered inherited and unique envoy rows");
    ModifierAnalyzer housingAnalysis;
    const auto housingDefinition = effects.GetModifierSystem().GetModifierDefinition(freshWater);
    check(housingDefinition && !global.GetEffectAnalyzer().InitializeModifierAnalysis(
              std::make_shared<Modifiers::DefinitionRef>(housingDefinition), housingAnalysis) &&
          housingAnalysis.CollectionAnalyzer && !housingAnalysis.EffectAnalyzer,
          "the native AI registry omits the unique freshwater effect");
    auto& received = envoys.players.at(5).received;
    const auto seed = f.gameplay.GetSeed();
    const auto draws = f.gameplay.GetCallCount();
    const auto value = [&](int count) { return ValueManager::InfluenceValue(count, 0, 0, 11, owner, other, &mods); };
    check(value(0) == FixedPoint{0} && value(1) == FixedPoint{20}, "first projected envoy gives capital culture");
    GlobalAi::ModList industrial;
    industrial.reserve(2);
    for (const auto* id : {small, medium}) {
        const auto definition = effects.GetModifierSystem().GetModifierDefinition(id);
        check(definition && global.GetEffectAnalyzer().InitializeModifierAnalysis(
                  std::make_shared<Modifiers::DefinitionRef>(definition), industrial.emplace_back()),
              "industrial influence attaches its production modifier");
    }
    const auto industrialValue = [&](int count) {
        return ValueManager::InfluenceValue(count, 0, 0, 11, owner, other, &industrial);
    };
    check(industrialValue(0) == FixedPoint{0} && industrialValue(1) == FixedPoint{10} &&
          industrialValue(3) == FixedPoint{10}, "industrial capital bonus, no workshop");
    capital.buildings.SetBuildingLocation(3, 0);
    check(industrialValue(2) == FixedPoint{10} && industrialValue(3) == FixedPoint{15},
          "third projected envoy activates workshop district production");
    capital.buildings.SetBuildingLocation(3, -1);
    envoys.SetTokensReceived(5, 0, 1);
    check(value(1) == FixedPoint{20} && value(2) == FixedPoint{30}, "missing amphitheater gives half value at three");
    capital.buildings.SetBuildingLocation(0, 0);
    check(value(2) == FixedPoint{40} && value(4) == FixedPoint{40} && value(5) == FixedPoint{60},
          "present amphitheater and both projected museum yields at six");
    GameModifierAnalysis analysis;
    AiMapChanges changes;
    analysis.Player = &owner;
    analysis.Opponent = PlayerTypes{5};
    analysis.TimeHorizon = 11;
    check(GameEffectAnalyzer::AnalyzeModifier(analysis, mods[3], changes) && !analysis.Player && !analysis.City &&
          !analysis.AnalysisDepth && analysis.ExpectedBonusValue == 20, "nested copy preserves collection ownership");
    relations.war_types.at(relations.index(0, 5)) = int(GameCore::WarTypes{Diplomacy::War::formal});
    analysis.Player = &owner;
    check(value(5) == FixedPoint{0} && GameEffectAnalyzer::AnalyzeModifier(analysis, mods[3], changes) &&
          analysis.ExpectedBonusValue == 0, "peace required by both value and subject set");
    relations.war_types.at(relations.index(0, 5)) = -1;

    AllPlayersAnalyzer players;
    analysis.Opponent = PlayerTypes{-1};
    players.Reset(analysis);
    f.turns.players[2].valid = true;
    f.turns.players[2].alive = false;
    check(players.GetNext(analysis) && analysis.Player == &owner &&
          players.GetNext(analysis) && analysis.Player == &f.game.players[1] &&
          players.GetNext(analysis) && analysis.Player == &other && !players.GetNext(analysis), "valid living slots in order");
    players.ClearCollection(analysis);
    analysis.Player = &owner;
    analysis.Opponent = PlayerTypes{5};
    players.Reset(analysis);
    check(players.GetNext(analysis) && analysis.Player == &owner && !players.GetNext(analysis), "preselected player once");
    PlayerGaveInfluenceRequirement minimum;
    check(!minimum.InitializeData({}, {}), "absent token argument");
    std::unique_ptr<const GameRequirementAnalysis::AnalysisData> data(minimum.InitializeData({{"MinimumTokens", "3"}}, {}));
    std::unique_ptr<const GameRequirementAnalysis::AnalysisData> copy(minimum.clone(data.get()));
    PlayerGaveMostInfluenceRequirement most;
    envoys.SetTokensReceived(5, 1, 3);
    analysis.Count = 2;
    check(!most.InitializeData({}, {}) && minimum.MeetsRequirement(analysis, copy.get(), changes) &&
          !most.MeetsRequirement(analysis, nullptr, changes), "threshold accepts a tie, most tokens requires a lead");
    ++analysis.Count;
    check(most.MeetsRequirement(analysis, nullptr, changes), "projected strict lead");
    check(envoys.GetSuzerain(5) == 1, "rival controls the city-state at three tokens");
    influence[0].tokens_to_give = 1;
    influence[0].tokens_per_threshold = 1;
    const auto grant = [&] { return GrantInfluenceEvaluator::Desirability(owner, other, &owner.GetDiplomaticAI()); };
    check(grant() == FixedPoint{58} &&
          global.GetDiplomaticActionEvaluators().Desirability(global.indices.diplomacy.DIPLOACTION_GRANT_INFLUENCE_TOKEN,
              owner, other, &owner.GetDiplomaticAI()) == FixedPoint{58},
          "registered grant values the amphitheater without a takeover on a tie");
    ++influence[0].tokens_to_give;
    check(grant() == FixedPoint{133} && received[0] == 1, "strict lead adds 75 without executing the grant");
    check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == draws, "influence analysis preserves gameplay RNG");
    envoys.SetTokensReceived(5, 0, 0);
    influenceReligion(f, envoys, effects);
    other.GetDiplomaticAI().Uninitialize();
    owner.GetDiplomaticAI().Uninitialize();
    f.game.GetSignals().envoys = nullptr;
    global.Uninitialize();
    active.game.effects = nullptr;
    context.context.m_pGameplayDatabase.reset();
    check(global.GetReligiousManager().empty(), "global teardown clears the player roster");
}

void warEvaluators() {
    using namespace GameCore::AI;
    using GameCore::FixedPoint;
    using GameCore::WarTypes;
    using GameCore::PlayerTypes;
    namespace def = GameCore::Definition;
    Fixture f;
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto& actions = const_cast<def::DiplomaticActionCollection&>(GameCore::Definitions::GetDiplomaticActionDefinitions());
    for (auto* name : {"DIPLOACTION_DECLARE_FORMAL_WAR", "DIPLOACTION_DECLARE_SURPRISE_WAR",
                       "DIPLOACTION_DECLARE_WAR_MINOR_CIV", "DIPLOACTION_THIRD_PARTY_WAR"}) {
        auto action = std::make_unique<def::DiplomaticAction>();
        action->SetCollectionIndex(actions.GetCount());
        action->SetDiplomaticActionType(name);
        actions.push_back(std::move(action));
    }
    GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    global.Initialize();
    global.m_valueHorizons = {10, 30, 50, 20};
    f.game.lists.majors = {1, 2};
    f.game.lists.minors = {0, 5};
    GameCore::Game::DiplomaticRelations relations{6};
    std::array<GameCore::Player::Diplomacy, 6> diplomacy;
    for (int id : {0, 1, 2, 5}) {
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
        f.turns.players[id].valid = true;
        f.turns.players[id].major = id == 1 || id == 2;
        f.config.slots[id].level = f.turns.players[id].major ? init::major : Religion::minor_level;
        f.config.slots[id].SetAsAI();
        diplomacy[id].player = id;
        relations.players[id] = &diplomacy[id];
    }
    auto& owner = f.game.players[0];
    auto& other = f.game.players[5];
    auto& major = f.game.players[1];
    owner.ever_alive = true;
    GrandStrategic strategy;
    strategy.bind(owner);
    auto targets = std::make_unique<Targets>();
    owner.external_targets = targets.get();
    Roster roster{f.source};
    GameCore::Player::Influence influence, recipient;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, roster.grants.techs, roster.grants.treasury, f.culture, roster.grants.culture,
                        influence, resources};
    upkeep.diplomacy = &diplomacy[0];
    roster.manager.upkeep = &upkeep;
    diplomacy[0].alive_majors = {1, 2};
    DismissalCommands::Player levy;
    Influence::EnvoyOrders envoys{relations};
    envoys.players.emplace(5, Influence::EnvoyPlayer{recipient, levy, Influence::Kind::minor});
    envoys.alive = {0, 1, 2, 5};
    f.game.GetSignals().envoys = &envoys;
    auto& ai = owner.GetDiplomaticAI();
    ai.Initialize(&owner);
    other.m_pkDiplomaticAi = &f.world.diplomacy.at(5);
    auto& preferences = ai.EditDiplomaticPreferences();
    preferences.assign(4, -1);
    const auto calls = f.gameplay.GetCallCount();
    const auto seed = f.gameplay.GetSeed();
    constexpr WarTypes formal{Diplomacy::War::formal};
    constexpr WarTypes surprise{Diplomacy::War::surprise};
    constexpr FixedPoint invalid{-9999};
    check(DeclareWarEvaluator::Desirability(owner, other, &ai, formal) == invalid &&
          SurpriseWarEvaluator::Desirability(owner, other, &ai, surprise) == invalid &&
          MinorCivWarEvaluator::Desirability(owner, major, &ai) == invalid,
          "disfavored action precedes the minor-war level gate");
    f.config.slots[1].SetAsHuman();
    ms_bForceDeclarWarWithHuman = true;
    check(DeclareWarEvaluator::Desirability(owner, major, &ai, formal) == FixedPoint{20} &&
          DeclareWarEvaluator::Desirability(owner, other, &ai, formal) == invalid,
          "forced declaration bypasses preference only for a human opponent");
    ms_bForceDeclarWarWithHuman = false;
    preferences[0] = 1;
    check(DeclareWarEvaluator::Desirability(owner, other, &ai, formal) == FixedPoint{0},
          "favored declaration uses the fresh handler's zero value and penalties");
    preferences[2] = 1;
    check(MinorCivWarEvaluator::Desirability(owner, major, &ai) == FixedPoint{0},
          "major target excluded after preference");
    check(ThirdPartyWarEvaluator::Desirability(owner, other, &ai) == invalid &&
          JointWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{0},
          "no major war and no eligible early denouncement");
    ai.OnHasMet(&owner, &major);
    diplomacy[1].denounced_turn[0] = 1;
    check(DeclareWarEvaluator::Desirability(owner, major, &ai, formal) == invalid &&
          JointWarEvaluator::Desirability(owner, major, &ai) == FixedPoint{0} &&
          JointWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{-4999.5f},
          "contact caches the invalid war value, excludes the selected partner and halves negative joint value");
    for (int id : {1, 2}) relations.war_types.at(relations.index(0, id)) = int(formal);
    check(SurpriseWarEvaluator::Desirability(owner, major, &ai, surprise) == FixedPoint{-1} &&
          SurpriseWarEvaluator::Desirability(owner, other, &ai, surprise) == invalid &&
          ThirdPartyWarEvaluator::Desirability(owner, major, &ai) == invalid,
          "major war count gate differs from disfavor and an enemy cannot join");
    preferences[3] = 1;
    check(ThirdPartyWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{10100},
          "missing-state worth plus fifty for each active major war");
    check(ValueManager::Value(surprise, 1, 5, owner, PlayerTypes{5}, false) == invalid,
          "no known target preserves the invalid war value before costs");
    preferences[1] = 1;
    check(SurpriseWarEvaluator::Desirability(owner, other, &ai, formal) == FixedPoint{5},
          "surprise war applies the threat floor even to an invalid target value");
    relations.SetHasMet(0, 2, 1);
    check(ValueManager::WarmongerCost(formal, 2, 0, owner, PlayerTypes{5}) == FixedPoint{0},
          "met third party contributes a normalized zero");

    const auto& mods = other.GetDiplomaticAI().GetInfluenceModifiers();
    check(mods.empty() && ValueManager::InfluenceValue(3, 1, 0, 30, owner, other, &mods) == FixedPoint{0},
          "unconfigured recipient has no trait benefits");
    const auto grant = [&] { return GrantInfluenceEvaluator::Desirability(owner, other, &ai); };
    check(grant() == FixedPoint{50} && GrantInfluenceEvaluator::Desirability(owner, major, &ai) == FixedPoint{0},
          "unclaimed minor and major recipient");
    f.turns.players[5].alive = false;
    check(grant() == FixedPoint{0}, "dead city-state excluded");
    f.turns.players[5].alive = true;
    auto& received = envoys.players.at(5).received;
    received[0] = 2;
    received[1] = 4;
    levy.suzerain = 1;
    influence.tokens_to_give = 1;
    influence.tokens_per_threshold = 1;
    check(grant() == FixedPoint{0}, "tie does not displace suzerain");
    ++influence.tokens_to_give;
    check(grant() == FixedPoint{75} && MinorCivWarEvaluator::Desirability(owner, other, &ai) == invalid,
          "projected lead earns influence, favored war retains unadjusted target value when behind");
    received[0] = 4;
    check(MinorCivWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{0},
          "favored attack is suppressed at two or more tokens tied for the lead");
    preferences[2] = 0;
    received[0] = 1;
    relations.alliance_types.at(relations.index(0, 1)) = 0;
    check(MinorCivWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{-800},
          "allied suzerain clears the war value before subtracting the penalty");
    relations.alliance_types.at(relations.index(0, 1)) = -1;
    relations.SetHasDeclaredFriendship(0, 1, true, 1);
    check(MinorCivWarEvaluator::Desirability(owner, other, &ai) == FixedPoint{-10199},
          "friendship adds two hundred to lost influence without clearing the war value");
    levy.suzerain = 0;
    check(grant() == FixedPoint{0}, "no bonus for defending own suzerainty");
    check(DeclareWarEvaluator::Cost(owner, other, &ai, formal) == FixedPoint{0} &&
          SurpriseWarEvaluator::Cost(owner, other, &ai, surprise) == FixedPoint{0} &&
          MinorCivWarEvaluator::Cost(owner, other, &ai) == FixedPoint{0} &&
          JointWarEvaluator::Cost(owner, other, &ai) == FixedPoint{0} &&
          ThirdPartyWarEvaluator::Cost(owner, other, &ai) == FixedPoint{0} &&
          GrantInfluenceEvaluator::Cost(owner, other, &ai) == FixedPoint{0},
          "all six contact costs are zero");
    check(f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == calls,
          "contact scores do not advance gameplay RNG");
    f.game.GetSignals().envoys = nullptr;
    roster.manager.upkeep = nullptr;
    owner.external_targets = nullptr;
    other.m_pkDiplomaticAi = nullptr;
    ai.Uninitialize();
    global.Uninitialize();
}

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
    diplomacy.SetNoOccupationPenalties(true);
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

void palace_works() {
    Fixture f;
    auto& w = f.world;
    Relics::Rules rules;
    rules.buildings.resize(2);
    rules.buildings[1].rows = {{7, 1}};
    rules.definitions = {{4}};
    rules.valid = {{7, 4}};
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(0, 0, "First", 1);
    culture.works.emplace_back(0, 0, "Second", 2);
    w.culture = &culture;
    const std::vector<GameCore::City::GreatWorkBuilding> rows{{0, {{7, 2}}}, {1, {{7}, {7, 1}, {7, 0}}}};
    std::vector<Int> removed{33};
    w.FindandMovetoNewCapital(0, rows, &removed);
    check(removed == std::vector<Int>{33, 1, 0}, "no successor still records all occupied palace slots");
    auto& city = f.create();
    removed.clear();
    w.FindandMovetoNewCapital(0, rows, &removed);
    check(city.identity.capital && city.identity.great_works == 1 &&
          w.GreatWorks(city).GetGreatWorkInSlot(1, 0) == 1 && removed == std::vector<Int>{1, 0},
          "palace placement in slot order, including overflow in removal list");
}

void transfer_snapshots() {
    DistrictEntry district;
    check(district.location == PlotCoord::Default() && district.id.GetBits() == 0xffffffff0000ffffull,
          "default district identity");
    district.location = center;
    district.type = 7;
    district.complete = district.pillaged = true;
    district.garrison = 2;
    district.outer = 9;
    district.cost = 300;
    district.id = {GameCore::PlayerTypes(2), 0x78120005u, GameCore::Player::ComponentID::DISTRICT};
    DistrictEntry copy{std::move(district)};
    check(copy.location == center && copy.type == 7 && copy.complete && copy.pillaged &&
          copy.garrison == 2 && copy.outer == 9 && copy.cost == 300 && copy.id == district.id &&
          district.location == center, "moving district snapshot retains all values in both records");
    CityTransfer::ImprovementEntry improvement;
    check(improvement.location == PlotCoord::Default() && improvement.id.GetBits() == 0xffffffff0000ffffull,
          "default improvement ID");
    improvement.location = center;
    improvement.type = 3;
    improvement.id = {GameCore::PlayerTypes(1), 0x20004, GameCore::Player::ComponentID::IMPROVEMENT};
    improvement.pillaged = true;
    CityTransfer::ImprovementEntry moved{std::move(improvement)}, assigned;
    check(moved.type == 3 && moved.location == center && moved.pillaged && moved.id == improvement.id,
          "improvement snapshot move");
    check(&(assigned = std::move(moved)) == &assigned && assigned.location == center &&
          assigned.type == 3 && assigned.pillaged && assigned.id == improvement.id && moved.pillaged,
          "improvement snapshot assignment leaves source intact");
}

void move_capital() {
    Fixture f;
    auto& w = f.world;
    check(f.cities.GetGameAverageCitySize() == 0 && !f.cities.EditOriginalCapitalCity(0),
          "no major cities or original capital");
    auto& source = f.create(0, center, true);
    auto& next = f.create(0, {22, 9});
    auto& foreign = f.create(1, {32, 8});
    auto& minor = f.create(free_id, {7, 15});
    source.city.population = 2;
    next.city.population = 6;
    foreign.city.population = 3;
    minor.city.population = 20;
    check(f.cities.GetGameAverageCitySize() == 3 && f.cities.EditOriginalCapitalCity(0) == &source,
          "mean over all major cities, truncating final division");
    w.MoveCapital(0, nullptr);
    w.MoveCapital(1, &foreign);
    f.cities.capital_buildings[1] = false;
    w.MoveCapital(0, &next);
    check(source.IsCapital() && !foreign.IsCapital() && !next.IsCapital(), "capital move guards");
    f.cities.capital_buildings = {true, true};
    source.buildings.SetBuildingLocation(0, f.map.GetPlotIndex(center));
    const auto index = f.map.GetPlotIndex(next.GetLocation());
    f.cities.plots.at(index).continent = 17;
    Relics::Rules rules;
    rules.buildings.resize(2);
    rules.buildings[1].rows = {{7,1}};
    rules.definitions = {{4}};
    rules.valid = {{7,4}};
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(0, 0, "First", 1);
    culture.works.emplace_back(0, 0, "Second", 2);
    w.culture = &culture;
    w.GreatWorks(source).works = {{0, {{7,0}}}, {1, {{7}, {7,1}}}};
    std::array<Governors::Site, 1> sites{{{source.key.id, source.identity}}};
    Governors::Rules definitions;
    auto& player = *std::ranges::find(w.loyalty, 1, &GameCore::Player::CulturalIdentity::id);
    GameCore::Player::Governors visitors{player, w.pressure, definitions, sites};
    auto& envoy = visitors.instances[0];
    envoy.assigned = source.key;
    envoy.type = 0;
    w.city_rules[1].governors = &visitors;
    std::vector<Int> events;
    w.effects.palace_placed = [&](Hash event, PlotCoord location, Int building) {
        check(event == 0x07c83dae && location == next.GetLocation() && building == 1 &&
              !source.IsCapital() && next.IsCapital() && source.original_capital && !next.original_capital,
              "last capital building placed before changing original capital");
        events.push_back(-1);
    };
    w.effects.moved_work = [&](Hash event, WorkerCityID old, WorkerCityID target, Int item, Int building) {
        check(event == 0x9648f000 && old == source.key && target == next.key &&
              building == 1 && envoy.assigned == source.key, "work report before governor removal");
        events.push_back(item);
    };
    w.MoveCapital(0, &next);
    check(events == std::vector<Int>{-1,0,1} && source.buildings.HasBuilding(0) &&
          !source.buildings.HasBuilding(1) && next.buildings.GetBuildingLocation(1) == index &&
          w.GreatWorks(next).GetGreatWorkInSlot(1, 0) == 0 && !source.identity.great_works,
          "all capital works attempted and reported in slot order even with limited capacity");
    check(!source.original_capital && next.original_capital && f.cities.EditOriginalCapitalCity(0) == &next &&
          f.cities.players.at(0).home_continent == 17 && f.game.players[0].capital == next.GetLocation() &&
          w.pressure.player(0).capital == &next.identity && envoy.assigned == Governors::unassigned &&
          !f.gameplay.calls, "capital views, home continent and foreign governor");
    next.original_capital = false;
    foreign.original_capital = true;
    foreign.identity.original_owner = 0;
    check(f.cities.EditOriginalCapitalCity(0) == &foreign, "original capital can have another owner");
}

void capital_production() {
    Fixture f;
    auto& first_city = f.create(0, center, true);
    auto& second = f.create(0, {20,8});
    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World terrain{builder};
    std::array<ZoningDefinition, 2> types{};
    f.defs.districts = {{PlotYield::city_center}, {1}};
    DistrictConstruction::World sites{terrain, types};
    GameCore::Player::Districts player{types, {0,30}};
    GameCore::City::Districts district{player, f.plots, {}}, project{player, f.plots, {}};
    DistrictConstruction::Construction a{sites, second}, b{sites, first_city};
    a.Bind(district);
    b.Bind(project);
    district.move_capital_district = 1;
    const auto* site = f.map.GetAdjacentPlot(second.GetLocation(), 2);
    auto& plot = f.plots.plots.at(site->index);
    plot.owner = 0;
    plot.city_id = second.key.id;
    check(second.queue.PostCreateDistrict(1, site->index, false) && second.IsCapital() &&
          !first_city.IsCapital() && second.original_capital, "live district completion moves palace");
    std::array<ProjectDefinition, 1> definitions{};
    definitions[0].cost = 10;
    ProjectStats stats{{0}};
    ProjectProduction production{definitions, stats};
    production.move_capital_project = 0;
    auto& queue = first_city.queue;
    queue.effects.projects = &production;
    queue.projects_q8 = {2560};
    queue.entries = {{{ProductionKind::project,0}}};
    BuildProgressStatus status;
    check(queue.CheckIfProjectFinished({}, status) && first_city.IsCapital() && first_city.original_capital &&
          !second.IsCapital() && !queue.Front() && !f.gameplay.calls, "project returns palace to original city");
}

void destroy_and_relocate() {
    Fixture f;
    auto& w = f.world;
    auto& palace = f.create(0, center, true);
    auto& next = f.create(0, {20, 7});
    auto& small = f.create(0, {29, 8});
    const auto key = palace.key;
    Relics::Rules rules;
    rules.buildings.resize(2);
    rules.buildings[1].rows = {{7,1}};
    rules.definitions = {{4}};
    rules.valid = {{7,4}};
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(0, 0, "First", 1);
    w.culture = &culture;
    w.GreatWorks(palace).works = {{1, {{7,0}}}};
    check(!w.DestroyCityAndMoveCapital(nullptr, false) && w.DestroyCityAndMoveCapital(&small, true) &&
          palace.IsCapital() && !next.IsCapital(), "non-capital destruction does not choose a successor");
    check(w.DestroyCityAndMoveCapital(&palace, false) && !w.Find(key) && next.IsCapital() &&
          w.GreatWorks(next).GetGreatWorkInSlot(1, 0) == 0 && w.pressure.player(0).capital == &next.identity &&
          std::ranges::count(f.steps, Step::remove_parks) == 1 && !f.gameplay.calls,
          "save palace works before deletion and relocate only after roster removal");
}

void registered_parks() {
    for (bool transferring : {false, true}) {
        Fixture f;
        auto& source = f.create();
        const auto key = source.key;
        GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
        Components::Context context;
        Components::Game registry{context, [](auto, auto) {
            return [] { return std::make_unique<Components::Component>(); };
        }};
        GameCore::Game::NationalParks::RegisterComponent(registry, "GameNationalParks", [&] { return GameCore::Game::NationalParks::CreateComponent(builder).release(); });
        registry.resolve_map = Simulation::Test::MapFactory;
        registry.CreateComponents();
        f.game.components = &registry;
        auto* parks = GameCore::Game::NationalParks::Edit(registry);
        const PlotCoord base{14, 8};
        auto& plot = f.plots.plots.at(f.map.GetPlotIndex(base));
        plot.owner = key.owner;
        plot.city_id = key.id;
        parks->DesignatePark(0, base);
        bool removed = false;
        parks->removed = [&](int owner, PlotCoord location) {
            removed = owner == 0 && base == location && f.world.Find(key) == &source &&
                source.identity.location == center && !parks->IsNationalPark(base);
        };
        f.world.Destroy(&source, transferring);
        check(removed != transferring && parks->IsNationalPark(base) == transferring &&
              !f.world.Find(key) && !std::ranges::count(f.steps, Step::remove_parks) && !f.gameplay.calls,
              "registered parks survive transfer, otherwise removal precedes placement cleanup");
    }
}

void destroy_by_district() {
    Fixture f;
    auto& w = f.world;
    auto& city = f.create();
    const auto key = city.key;
    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World terrain{builder};
    std::array<ZoningDefinition, 2> types{};
    f.defs.districts = {{PlotYield::city_center}, {1}};
    DistrictConstruction::World sites{terrain, types};
    GameCore::Player::Districts player{types, {0, 30}};
    GameCore::City::Districts work{player, f.plots, {}, f.map.GetPlotIndex(center)};
    DistrictConstruction::Construction placement{sites, city};
    placement.Bind(work);
    const auto other = f.map.GetAdjacentPlotLocation(center, 1);
    for (auto location : {center, other}) {
        auto& tile = f.plots.plots.at(f.map.GetPlotIndex(location));
        tile.owner = 0;
        tile.city_id = key.id;
    }
    auto* home = placement.Create(center, 0, true, false);
    auto* district = placement.Create(other, 1, true, false);
    w.DestroyDistrict(sites, nullptr, false);
    w.DestroyDistrict(sites, district, false);
    check(w.Find(key) && sites.placed.size() == 1 && player.GetCount() == 1 &&
          city.GetDistricts().GetDistrictByIndex(0) == home, "ordinary district removal keeps city");
    PlotYield::DistrictState state{1};
    DistrictWork orphan{state, f.map.GetPlotIndex(other)};
    check(player.Add(orphan), "register orphan");
    w.DestroyDistrict(sites, &orphan, false);
    check(player.GetCount() == 1 && !orphan.IsMarkedForDelete(), "orphan removed only from player container");
    city.districts.ids.push_back(0x50007);
    w.DestroyDistrict(sites, home, true);
    check(!w.Find(key) && !player.GetCount() && sites.placed.empty() && work.districts.empty() &&
          !std::ranges::count(f.steps, Step::remove_parks) && !f.gameplay.calls,
          "center forwards transfer flag and destroys city including unresolved district IDs");
}

void loyalty() {
    Fixture f;
    auto& w = f.world;
    w.rules.start = 73;
    auto& city = f.create();
    check(city.identity.GetLoyalty() == 73 * 256, "new city uses loyalty start");
    auto& s = w.state(city);
    for (Int id : {-1, 0, free_id}) city.identity.BeginMartialLaw(f.game, id);
    check(!city.identity.IsMartialLaw(), "no martial law against self or non-major");
    city.identity.BeginMartialLaw(f.game, 1);
    check(city.identity.GetMartialLawTarget() == 1 && city.identity.IsMartialLaw(), "martial law target");
    city.identity.EndMartialLaw();
    check(city.identity.GetMartialLawTarget() == -1, "martial law reset");
    w.rules = {82, 83, 84, 41, 42, 43};
    const std::vector<GameCore::City::PlayerIdentityPresence> old{
        {GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(1234), true},
        {GameCore::PlayerTypes(2), GameCore::FixedPoint::FromRaw(42), false}};
    auto& local = city.identity;
    local.transfer_player = s.activation.transfer_player = 3;
    w.DoCityTransferred(city, old, 1, CityTransfer::combat, 799);
    check(local.loyalty_q8 == 42 * 256 && city.identity.IsMartialLaw(), "original owner combat");
    local.original_owner = 1;
    SetOwnerBeforeOccupation(city, 0);
    w.DoCityTransferred(city, old, 1, CityTransfer::combat, 799);
    check(local.loyalty_q8 == 43 * 256, "pre-occupation owner combat");
    SetOwnerBeforeOccupation(city, 2);
    f.turns.players[1].alive = false;
    w.DoCityTransferred(city, old, 1, CityTransfer::combat, 799);
    check(local.loyalty_q8 == 41 * 256 && !city.identity.IsMartialLaw(), "defeated previous owner");
    w.DoCityTransferred(city, old, 1, rejected, 799);
    check(local.loyalty_q8 == 799 && local.accumulated.empty(), "preserve fractional loyalty");
    w.DoCityTransferred(city, old, 1, liberation, 799);
    check(local.loyalty_q8 == 84 * 256, "liberation");
    w.DoCityTransferred(city, old, 1, init::none, 799);
    check(local.loyalty_q8 == 82 * 256, "other transfers use starting loyalty");
    std::vector<Int> expelled;
    w.effects.signal = [&](Step step, GameCore::City::Instance&, Int other) {
        if (step == Step::expel) expelled.push_back(other);
    };
    w.effects.placement = [&](WorkerCityID key, Int reason) {
        check(key == city.key && reason == 6 && expelled.empty(), "placement before expulsion");
    };
    w.DoCityTransferred(city, old, 1, cultural, 799);
    check(local.loyalty_q8 == 83 * 256 && local.accumulated[0].bRejectedCity &&
          local.accumulated[1].xIdentityTotal.raw == 42 && local.transfer_player == -1 &&
          s.activation.transfer_player == -1 && expelled == std::vector<Int>{2, 1, 3},
          "cultural history, target clearing and major order");
    auto& free = f.create(free_id, {22, 12});
    w.DoCityTransferred(free, old, 0, rejected, 799);
    check(free.identity.loyalty_q8 == 82 * 256 && free.identity.HasBeenRejectedByPlayer(1),
          "rejecting to free cities restores accumulated influence");
}

void forecast() {
    Fixture f;
    auto& w = f.world;
    auto& roster = f.cities.players[0];
    roster.SetHomeContinent(5);
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
    tile.continent = 5;
    auto& coast = f.cities.plots.at(f.map.GetAdjacentPlot(center, 1)->index);
    coast.water = true;
    coast.landmass = 7;
    f.cities.landmass_sizes[7] = 10;
    auto& owner = *std::ranges::find(w.loyalty, 0, &GameCore::Player::CulturalIdentity::id);
    owner.ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    w.RefreshViews();
    const auto predict = [&] {
        return GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(w.pressure, 0, center, false);
    };
    check(predict() == 25600, "vacant city site on coastal home continent");
    coast.impassable = true;
    check(predict() == 5120, "live coast gate and era starting population");
    coast.impassable = false;
    auto& city = f.create();
    check(city.identity.IsAlwaysFullyLoyal(w.pressure) && w.pressure.plot_owner(center) == 0,
          "new city inherits the coastal loyalty query");
    auto* result = w.Transfer(city, 1, cultural);
    check(result && w.pressure.plot_owner(center) == 1 && !result->identity.IsAlwaysFullyLoyal(w.pressure) &&
          predict() == 25600 && !f.gameplay.calls, "new owner and hypothetical founder are distinct");
}

void tradeLifecycle() {
    Fixture f;
    auto& origin = f.create(0, center, true);
    auto& target = f.create(1, {23, 10});
    const auto from = origin.key, to = target.key;
    const auto start = origin.GetTrade().plot, end = target.GetTrade().plot;
    GameCore::Trade::Manager routes{f.map};
    routes.Bind(f.cities);
    for (int id : {0, 1, 2}) routes.players[id].Initialize(id, true, {routes.yield_count, 10, 9});
    auto& player = routes.players[0];
    player.met.insert(1);
    player.capacity = 1;
    player.revealed = {start, end};
    player.units.emplace_back(Trade::UnitID{0, 262147}, start);
    routes.graph.AddPath(from, to, {start, end});
    auto& field = target.archive.variables.at(57);
    field.dirty = false;
    check(field.name == "m_kTrade" && field.value == &target.GetTrade() &&
          routes.FindCityTrade(to) == &target.GetTrade() && routes.CityTradeAt(end) == &target.GetTrade(),
          "route endpoint is the live archive field");
    check(routes.StartRoute(player.units.front(), from, to, -1) && field.dirty &&
          target.GetTrade().GetNumForeignRoutesPassingThrough() == 1 &&
          origin.GetTrade().CountOutgoingRoutes(&routes) == 1 && target.GetTrade().CountIncomingRoutes(&routes) == 1,
          "route creation edits the recipient archive");
    field.dirty = false;
    routes.ExpireRoute(from, to);
    check(field.dirty && !target.GetTrade().GetNumForeignRoutesPassingThrough() &&
          origin.GetTrade().HasActiveTradingPost(0, routes) && target.GetTrade().HasActiveTradingPost(0, routes),
          "expiration creates both posts and removes the passing route");
    target.EditTrade().ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes{0}, GameCore::FixedPoint::FromRaw(511));
    check(routes.StartRoute(player.units.front(), from, to, -1), "restart before transfer");
    bool cancelled = false;
    routes.effects.ended = [&](const GameCore::Trade::Route&, bool completed) {
        cancelled = !completed && routes.FindCityTrade(to) == &target.GetTrade() &&
                    !target.GetTrade().GetNumForeignRoutesPassingThrough();
    };
    auto* recipient = f.world.Transfer(target, 2, cultural);
    check(recipient && cancelled && !routes.HasOutgoingRoute(from, to) && !routes.FindCityTrade(to) &&
          routes.CityTradeAt(end) == &recipient->GetTrade() && &recipient->GetTrade().GetCity() == recipient &&
          !recipient->GetTrade().m_vbConstructedTradingPosts[0] &&
          !recipient->GetTrade().GetFlatYieldBonusForDomestic(GameCore::YieldTypes{0}).raw && !recipient->GetTrade().GetNumForeignRoutesPassingThrough(),
          "transfer cancels before erasure and creates a fresh city component");
}

void amenityDeductions() {
    using Growth = GameCore::City::Growth;
    Fixture f;
    Player recipient{f.world, 1};
    Roster from{f.source}, to{recipient};
    for (int id : {0, 1}) {
        f.turns.players[id].valid = true;
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
    }
    auto& city = f.create();
    auto& other = f.create(0, {23, 10});
    city.city.population = 6;
    other.city.population = 2;
    city.growth.amenities.civics = 5;
    const Economic rules{100};
    const auto total = [&](const auto& record) { return Growth::GetAmenities(record.growth, rules); };
    check(total(city) == 5 && !total(other), "founded city amenities before upkeep");

    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{rules, {}};
    PlayerUpkeep active{f.techs, from.grants.techs, from.grants.treasury, f.culture, from.grants.culture,
                        influence, resources};
    GameCore::Player::Diplomacy diplomacy;
    diplomacy.player = 0;
    diplomacy.alive_majors = {0, 1};
    diplomacy.weariness[1] = 29;
    active.diplomacy = &diplomacy;
    from.manager.upkeep = &active;
    Diplomacy::WearinessDistribution distribution{rules, 10};
    Diplomacy::RelationSources source{&f.cities.players.at(0), &f.game.players[0]};
    distribution.ApplyWarWeariness(diplomacy, source);
    check(Growth::GetAmenitiesLostFromWarWeariness(city.growth.amenities) == 2 &&
          total(city) == 3 && !total(other), "only the largest city receives the two losses");
    auto copied = city.GetGrowth();
    check(!copied.sources.amenities.queue && Growth::GetAmenities(copied.sources, rules) == 5,
          "a detached growth copy retains modifiers without borrowing city services");
    auto query = city.growth;
    query.amenities.bankruptcy = query.amenities.war_weariness = 99;
    from.grants.treasury.SetGoldBalance(-256);
    from.grants.treasury.ApplyBankruptcyPenalties();
    check(Growth::GetAmenities(query, rules) == 2 && total(city) == 2 && total(other) == -1,
          "live treasury and diplomacy replace resolved values once");
    GameCore::Cache::City::Growth snapshot{nullptr};
    snapshot.Initialize(&city.GetGrowth(), true, rules);
    check(snapshot.GetAmenitiesLostFromWarWeariness() == 2 && snapshot.GetAmenitiesLostFromBankruptcy() == 1 &&
          snapshot.GetAmenities() == 2, "cached deductions agree with the live total");
    active.diplomacy = nullptr;
    check(total(city) == 4, "removing diplomacy immediately removes its deduction");
    active.diplomacy = &diplomacy;
    const auto id = city.GetID();
    auto* moved = f.world.Transfer(city, 1, cultural);
    check(moved && moved->GetID() == id && !Growth::GetAmenitiesLostFromWarWeariness(moved->growth.amenities) &&
          total(*moved) == moved->growth.amenities.civics, "same full ID under a new owner drops both penalties");
    GameCore::Player::Diplomacy next;
    next.player = 1;
    next.alive_majors = {0, 1};
    next.weariness[0] = 10;
    PlayerUpkeep acquired{f.techs, to.grants.techs, to.grants.treasury, f.culture, to.grants.culture,
                          influence, resources};
    acquired.diplomacy = &next;
    to.manager.upkeep = &acquired;
    distribution.ApplyWarWeariness(next, {&f.cities.players.at(1), &f.game.players[1]});
    check(Growth::GetAmenitiesLostFromWarWeariness(moved->growth.amenities) == 1 &&
          total(*moved) == moved->growth.amenities.civics - 1, "recipient allocates its own losses");
    from.manager.upkeep = to.manager.upkeep = nullptr;
}

void transferCityBuild() {
    Fixture f;
    Player recipient{f.world, 1};
    Roster from{f.source}, to{recipient};
    GameCore::AI::Control::Manager oldControl, newControl;
    GameCore::AI::CityManager oldManager{from}, newManager{to};
    oldManager.Initialize(oldControl);
    newManager.Initialize(newControl);
    auto& old = f.create();
    old.EditCityBuildAI().defaultBuildValue().raw = 777;
    const auto slot = old.city_build_ai_id;
    auto* city = f.world.Transfer(old, 1, cultural);
    check(city && !oldManager.Find(slot) && city->HasCityBuildAI() &&
          city->GetCityBuildAI().GetComponentID() == ComponentID{PlayerTypes(1), slot, ComponentID::AI_CITYBUILD} &&
          newManager.Find(slot) == &city->GetCityBuildAI() && !city->EditCityBuildAI().defaultBuildValue().raw,
          "transfer retires the source component and initializes a separate recipient archive");
    auto* recycled = oldManager.Create();
    check(recycled && recycled->GetComponentID().GetID() == 0x20000 && !recycled->GetCity() &&
          !recycled->GetAutoArchive().GetID() && !recycled->defaultBuildValue().raw && !f.gameplay.calls,
          "the old owner independently reuses its released slot");
}

void transfer() {
    Fixture f;
    auto& w = f.world;
    auto& old = f.create(0, center, true);
    auto& next = f.create(0, {21, 8});
    f.create(1, {31, 11}, true);
    const WorkerCityID key = old.key;
    old.city.population = 5;
    constexpr Hash retained = 0x64a77ab9;
    old.EditDynamicProperties()[retained].Set(-71);
    old.EditDynamicProperties()[21].Set(8);
    next.EditDynamicProperties()[21].Set(9);
    TransferCityProperties({}, next);
    check(next.GetDynamicProperties().size() == 1, "absent transfer property");
    TransferCityProperties(old.GetDynamicProperties(), next);
    check(next.GetDynamicProperties().at(retained).AsInt() == -71 &&
          next.GetDynamicProperties().at(21).AsInt() == 9, "only the transfer key is overlaid");
    old.EditDynamicProperties()[retained].Set(41);
    old.city.growth.food_q8 = 321;
    old.buildings.entries[0] = {static_cast<std::int16_t>(f.map.GetPlotIndex(center)), 3, true};
    old.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(111), true}};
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
    check(a.yield_effect && a.valid_domains && b.yield_effect && b.valid_domains &&
          f.cities.PlotModifiers().GetCollection().size() == 23, "live purchased plot effects and domain masks");
    a.improvement = 7;
    b.improvement = 8;
    a.improvement_owner = b.improvement_owner = 0;
    w.effects.can_build = [](Int type, Int owner) { return type == 7 && owner == 1; };
    w.diplomacy[0].occupying[1] = true;
    auto* created = w.Transfer(old, 1, cultural);
    check(created && created->key.owner == 1 && created->key.id == 131073 &&
          !w.FindCity(0, key.id) && !w.diplomacy[0].occupying[1], "remove before creating fresh ID");
    check(created->GetDynamicProperties().size() == 1 &&
          created->GetDynamicProperties().at(retained).AsInt() == 41, "property saved before destruction");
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
    try { w.Transfer(*created, 0, init::none); }
    catch (const std::invalid_argument&) { refused = true; }
    check(refused && w.Find(created->key) == created, "unsupported path fails before removal");
    w.Destroy(nullptr);
    const auto header = created->GetAutoArchive().getHeader();
    const FAutoArchiveHeader stale{ComponentID{PlayerTypes(1), 65537, ComponentID::CITY}.GetBits(), "City", 2};
    check(header.GetID() == ComponentID{PlayerTypes(1), 131073, ComponentID::CITY}.GetBits() &&
          !w.Find({1, 65537}) && w.Find(created->key) == created &&
          GameCore::City::Manager::DestroyCity(w, stale) &&
          !GameCore::City::Manager::DestroyCity(w, header), "archive destruction finds the occupied slot once");
    check(!w.Find({1, 131073}) && !w.pressure.at(center) && !a.purchased &&
          f.religions.ever_alive_cities.size() == 2, "transfer teardown");
}

void transfer_culture() {
    Fixture f;
    auto& old = f.create();
    auto& source = old.EditCulture();
    source.stored_q8 = 801;
    source.plots_acquired = 15;
    source.plots_from_culture = 7;
    source.next_plot = 88;
    source.ChangeBorderExpansionModifier(42);
    source.SetNoCultureBorderExpansion(true);
    source.SetMinEraEnhancedTourismModifier(3, 150);
    source.ChangeGreatWorkYieldModifier(1, 2, 7, 135);
    source.tourism_modifiers.push_back({2, 2, true, false, 125, 3});
    source.expended_person_tiles = 3;
    old.EditCulture().ChangeLoyaltyFromGreatWorksCitizen(9);
    bool refused = false;
    try { (void)f.world.Transfer(old, 1, init::none); }
    catch (const std::invalid_argument&) { refused = true; }
    check(refused && f.world.Find(old.key) == &old && source.stored_q8 == 801 &&
          source.tourism_modifiers.size() == 1 && source.GetGreatWorkYieldChange(1, 2) == 7 &&
          !f.gameplay.calls && !f.map_random.calls, "invalid transfer leaves city culture alone");

    const std::array<Int, 1> extra{59};
    f.world.SetPurchasedPlots(old.key, extra);
    int initialized = 0;
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance* record, auto*, Int) {
        if (step != FoundCity::Step::initialized) return;
        ++initialized;
        auto& culture = record->turn.culture;
        check(&culture.EditCity() == record && !culture.stored_q8 && !culture.plots_acquired &&
              !culture.plots_from_culture && culture.next_plot == -1 && !culture.no_expansion &&
              !culture.expansion_modifier && culture.min_era == -1 && !culture.enhanced_percent &&
              culture.great_work_yields.empty() && culture.tourism_modifiers.empty() &&
              !culture.expended_person_tiles && !record->identity.GetLoyaltyFromGreatWorksCitizen(),
              "fresh recipient before founding and purchase restoration");
        culture.ChangeGreatWorkYieldModifier(1, 2, 4, 120);
        culture.tourism_modifiers.push_back({3, 1, false, true, 105, 17});
    };
    auto* result = f.world.Transfer(old, 1, cultural);
    check(initialized == 1 && result && f.cities.plots[59].purchased == result->key,
          "recipient restored distant purchase");
    const auto& current = result->GetCulture();
    check(&current.GetCity() == result && current.plots_acquired == 6 && !current.plots_from_culture &&
          !current.stored_q8 && current.great_work_yields.size() == 1 && current.GetGreatWorkYieldChange(1, 2) == 4 &&
          current.tourism_modifiers.size() == 1 && current.tourism_modifiers.front().source == 17 &&
          !f.gameplay.calls && !f.map_random.calls, "only founding annexations and recipient modifiers remain");
}

void transfer_gold() {
    Fixture f;
    f.gameplay.Initialize(930);
    f.map_random.Initialize(381);
    f.grants.types.resize(1);
    f.defs.terrains.resize(2);
    f.defs.districts.resize(1);
    f.cities.yield_rules = &f.plots;
    auto& old = f.create();
    const auto key = old.key;
    auto& source = old.EditGold();
    source.ChangeUnitCostModifier(0, 7);
    source.SetUnitFaithPurchaseEnabled(0, true);
    source.ChangeBuildingCostModifier(1, -11);
    source.SetBuildingFaithPurchaseEnabled(1, true);
    source.ChangeDistrictCostModifier(0, 20);
    source.terrain_modifiers[1] = 15;
    source.plot_cost_modifier = 12;
    source.purchase_districts = true;
    source.ChangeSiphonedGold(27);
    source.ChangeGoldFromCitizens(4);
    bool rejected = false;
    try { (void)f.world.Transfer(old, 1, init::none); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && f.world.Find(key) == &old && source.IsUnitFaithPurchaseEnabled(0) &&
          source.purchase_districts && source.GetSiphonedGold() == 27 && !f.gameplay.calls && !f.map_random.calls,
          "rejected transfer retains the original gold state");

    const auto fresh = [](GameCore::City::Instance& city) {
        const auto& gold = city.GetGold();
        check(&gold.GetCity() == &city && gold.rates == &*city.yields && city.yields->gold == &gold &&
              gold.unit_discount == std::vector<Int>(1) && gold.unit_faith == std::vector<Int>(1) &&
              gold.building_discount == std::vector<Int>(2) && gold.building_faith == std::vector<Int>(2) &&
              gold.district_discount == std::vector<Int>(1) && gold.terrain_modifiers == std::vector<Int>(2) &&
              !gold.plot_cost_modifier && !gold.purchase_districts && !gold.siphoned_gold && !gold.gold_per_citizen,
              "fresh city initializes gold from the current catalogs");
    };
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance* city, auto*, Int) {
        if (step != FoundCity::Step::initialized) return;
        fresh(*city);
        auto* previous = GameCore::Context::Globals::GetContext();
        Test::YieldEffectFixture effects({});
        auto& buildings = const_cast<GameCore::Definition::BuildingCollection&>(
            GameCore::Definitions::GetBuildingDefinitions());
        for (auto name : {"BUILDING_MONUMENT", "BUILDING_PALACE"}) {
            auto row = std::make_unique<GameCore::Definition::Building>();
            row->SetCollectionIndex(buildings.GetCount());
            row->SetBuildingType(name);
            buildings.push_back(std::move(row));
        }
        effects.definition->arguments = {{"Amount", "23"}};
        GameEffects::Effects::AdjustAllBuildingsPurchaseCost discount;
        check(discount.Initialize(effects.params) && discount.Apply(city), "recipient building discount");
        GameCore::Context::Globals::ms_pkCurrentContext = previous;
        city->EditGold().ChangeGoldFromCitizens(3);
    };
    auto* result = f.world.Transfer(old, 1, cultural);
    check(result && !f.world.Find(key) && result->GetOwner() == 1 && result->GetID() == key.id,
          "same numeric city ID under a new owner");
    auto& owner = f.grants.State(1);
    Simulation::Religion::FaithInputs faith{f.faith};
    CityPurchase purchase{result->queue, result->GetID(), owner.treasury, owner.religion, faith, f};
    check(purchase.gold == &result->GetGold() && purchase.GetBuildingCostModifier(1) == 23 &&
          !purchase.GetUnitCostModifier(0) && !purchase.GetDistrictCostModifier(0) &&
          !purchase.GetPlotCostModifier() && !purchase.GetPlotCostTerrainModifier(1) &&
          !purchase.CanPurchaseDistricts() && !purchase.gold->IsUnitFaithPurchaseEnabled(0) &&
          !purchase.gold->IsBuildingFaithPurchaseEnabled(1) && !purchase.gold->GetSiphonedGold() &&
          result->yields->GetGoldFromCitizens() == result->city.population * 3 * 256,
          "placement preserves recipient effects without copying source purchase or siphon state");
    f.cities.dispatch = {};
    auto& replacement = f.create(0, {20, 9});
    fresh(replacement);
    check(replacement.GetID() != key.id && (replacement.GetID() & 0xffff) == (key.id & 0xffff) &&
          purchase.GetBuildingCostModifier(1) == 23 && f.gameplay.seed == 930 && !f.gameplay.calls &&
          f.map_random.seed == 381 && !f.map_random.calls, "reused source slot has independent gold and no RNG");
}

void building_components() {
    Fixture f;
    f.cities.capital_buildings = {false, true, false, false};
    f.cities.unit_building_prerequisites = {{-1, 9}, {1, 5}, {2, 0}, {1, -1}, {2, 65535}, {1, 65538}};
    auto& city = f.create();
    auto& buildings = city.buildings;
    check(&buildings.EditCity() == &city && &buildings.GetCity() == &city && &city.gold.GetCity() == &city &&
          &city.citizens.GetCity() == &city && city.gold.building_discount.size() == 4 &&
          buildings.GetNumUnitsSupported(1) == 2 && buildings.GetNumUnitsSupported(2) == 0,
          "creation uses surviving low words of the last supported prerequisite");
    CityYields yields{city.city, city.citizens, city.queue, f.plots, city.plot_state};
    auto& slots = f.world.GreatWorks(city);
    yields.modifiers = yields.adjustments = yields.city_states = {{0, 1, 3}};
    yields.wonder_changes = {{1, 3}};
    yields.features = {{0, 1, 5}};
    slots.works = {{1, {{2, 3}}}};
    slots.extra = {{1, 2, 4}};
    city.identity.great_works = 1;
    buildings.names = {{1, {"Gallery"}}};
    buildings.entries[1] = {7, 2, true, 9};
    buildings.Reset(3, f.cities.unit_building_prerequisites, &yields, &slots);
    check(buildings.entries.size() == 3 && !buildings.HasBuilding(1) && !buildings.IsPillaged(1) &&
          buildings.GetEraCreated(1) == -1 && buildings.GetNumUnitsSupported(0) == -1 &&
          buildings.GetNumUnitsSupported(1) == 2 && buildings.names.empty(), "building defaults");
    check(!city.identity.great_works && yields.modifiers.empty() && yields.adjustments.empty() && yields.city_states.empty() &&
          yields.wonder_changes.empty() && yields.features.empty() && slots.works.empty() &&
          slots.extra.at(0).count == 4, "reset keeps extra grants only");
    buildings.Initialize(city, 4);
    std::array<BuildingDefinition, 4> defs{};
    defs[1].rules.wonder = defs[2].rules.wonder = defs[3].rules.wonder = true;
    buildings.entries[0].location = 10;
    buildings.entries[3].location = -2;
    check(!buildings.HasAnyWonders(defs) && !buildings.GetNumWonders(defs), "negative location missing");
    buildings.entries[1] = {0, -1, true, 6};
    buildings.entries[2].location = 3;
    buildings.SetEraCreated(1, 65534);
    buildings.DoFoundCity();
    check(buildings.HasAnyWonders(defs) && buildings.GetNumWonders(defs) == 2 &&
          buildings.GetEraCreated(1) == -2 && buildings.IsPillaged(1), "pillaged wonders count, signed era");
    buildings.names = {{1, {"Gallery", {{SavedText{"Founder"}, "hero"}}}}};
    slots.works = {{1, {{2, 3}}}};
    check(&slots.GetGreatWorkBuildings() == &slots.works, "work collection is borrowed");
    yields.modifiers = yields.adjustments = {{0, 1, 3}};
    BuildingEntry copy(city, slots);
    slots.works[0].slots[0].work = 7;
    buildings.names.clear();
    buildings.entries[1].location = 8;
    check(copy.buildings.works[0].slots[0].work == 3 && copy.modifiers.empty() && copy.adjustments.empty() &&
          copy.buildings.GetBuildingLocation(1) == 0 && &copy.buildings.GetCity() == &city,
          "copy constructor separates slots and omits active effects");
    auto& target = f.create(1, {23, 10});
    auto& target_slots = f.world.GreatWorks(target);
    CityYields rates{target.city, target.citizens, target.queue, f.plots, target.plot_state};
    rates.modifiers = rates.adjustments = rates.city_states = {{1, 1, 8}};
    rates.features = {{0, 1, 2}};
    rates.wonder_changes = {{1, 5}};
    target.buildings.CopyBuildings(std::move(copy), target_slots, &rates);
    check(&target.buildings.GetCity() == &target && target.buildings.GetBuildingLocation(1) == 0 &&
          target.buildings.GetEraCreated(1) == -2 && target.buildings.GetNumUnitsSupported(1) == 6 &&
          target.buildings.IsPillaged(1) && target.buildings.names.at(0).text.key == "Gallery" &&
          std::get<SavedText>(target.buildings.names.at(0).text.arguments.at(0).value).key == "Founder" &&
          target_slots.GetGreatWorkInSlot(1, 0) == 3 && target_slots.extra.at(0).count == 4,
          "transfer owns the snapshot and preserves the destination parent");
    check(rates.modifiers.empty() && rates.adjustments.empty() && rates.city_states.at(0).amount == 8 &&
          rates.features.at(0).amount == 2 && rates.wonder_changes.at(0).amount == 5,
          "copy moves two empty yield lists, other effects survive");
    BuildingProduction production{defs};
    target.queue.effects.buildings = &production;
    f.world.RefreshViews();
    check(target.identity.wonders == 2 && target.view.has_wonder, "wonder counts feed loyalty and religion");
    target.queue.effects.buildings = nullptr;
    BuildingEntry populated(city, slots);
    populated.modifiers = {{1, 2, 13}};
    populated.adjustments = {{1, 3, -8}};
    target.buildings.CopyBuildings(std::move(populated), target_slots, &rates);
    check(rates.modifiers.at(0).amount == 13 && rates.adjustments.at(0).amount == -8,
          "copy moves both lists even for populated snapshots");
}

void citizen_components() {
    Fixture f;
    auto& city = f.create();
    auto& workers = city.citizens;
    workers.plots = {{3, 2}};
    workers.focus = {{0, true, false}, {1, false, true}};
    workers.unassigned = -4;
    workers.assigned = 2;
    workers.pending_post_load = true;
    check(workers.GetNumUnassignedCitizens() == -4, "unassigned value is signed");
    workers.Initialize(city, 4);
    check(&workers.GetCity() == &city && workers.plots.size() == 37 && !workers.GetNumUnassignedCitizens()
          && !workers.assigned && !workers.pending_post_load && !workers.GetPlotIndexWorkers(0)
          && !workers.GetPlotForcedWorkers(0), "worker state clears independently of the host plot span");
    check(workers.focus.size() == 4 && workers.focus[0].favored && workers.focus[1].disfavored &&
          workers.focus[3].index == 3 && !workers.focus[3].favored && !workers.focus[3].disfavored,
          "focus flags resized without clearing prefix");
    CityCommandContext context{f.world, city};
    context.SetFavoredYield(2, true);
    check(context.IsYieldFavored(2) && context.IsYieldDisfavored(1) && context.Workers().yields[2].favored,
          "command without external focus uses city storage");
}

void citizen_transfer() {
    Fixture f;
    f.gameplay.Initialize(314);
    f.cities.yield_rules = &f.plots;
    f.defs.types = {0, 1, 2, 3, 4, 5};
    f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                     {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
    f.defs.terrains = PlotRows::terrains({{100}, {101}});
    f.defs.terrain_changes = {{100, {PlotYield::food, 4}}, {101, {PlotYield::production, 1}}};
    PlotYield::Player plot_player;
    f.plots.players.slots[1] = {1, &plot_player};
    auto& old = f.create();
    old.citizens.focus[0].favored = true;
    old.citizens.plots[1].forced = 1;
    old.citizens.pending_post_load = true;
    const WorkerPlot plots[]{{center}, {{13, 8}}, {{12, 9}}};
    f.plots.plots.at(f.map.GetPlotIndex(plots[1].location)).terrain = 0;
    f.plots.plots.at(f.map.GetPlotIndex(plots[2].location)).terrain = 1;
    std::vector<WorkerCityID> reports;
    f.world.effects.report_block = [&](GameCore::City::Instance& city, Hash, bool begin) {
        if (!begin) return;
        auto& workers = city.EditCitizens();
        check(&workers.GetCity() == &city && !workers.focus[0].favored &&
              !workers.GetPlotForcedWorkers(1) && !workers.pending_post_load,
              "transfer starts with the recipient's fresh citizens");
        workers.focus[1].favored = true;
        f.cities.workers = [&](GameCore::City::Instance&) {
            WorkerInputs inputs{.plots = plots};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.yield_rules = &f.plots;
            inputs.report_workers = [&](WorkerCityID key, PlotCoord, Int, Int) { reports.push_back(key); };
            return inputs;
        };
    };
    auto* next = f.world.Transfer(old, 1, cultural);
    check(next && next->citizens.GetPlotIndexWorkers(2) == 1 &&
          !next->citizens.GetPlotIndexWorkers(1) && next->citizens.assigned == 1 &&
          !next->citizens.unassigned && reports == std::vector{next->key},
          "population restoration scores with the recipient's live focus and reports its key");
    check(f.gameplay.seed == 314 && !f.gameplay.calls && !f.gameplay.resets &&
          !f.gameplay.locks && !f.map_random.calls, "citizen transfer consumes no RNG");
}

void captured_buildings() {
    Fixture f;
    auto& w = f.world;
    f.cities.capital_buildings = {false, true, false, false, false, false};
    auto& old = f.create(0, center, true);
    auto& successor = f.create(0, {21, 9});
    auto& receiver = f.create(1, {31, 9});
    const auto location = static_cast<std::int16_t>(f.map.GetPlotIndex(center));
    old.buildings.entries[0] = {location, 3, false};
    old.buildings.entries[3] = {location, 2, false};
    old.buildings.names = {{4, {"Named"}}};
    old.buildings.entries[4] = {location, 4, true};
    old.buildings.entries[5] = {location, 4, false};
    Relics::Rules rules;
    rules.buildings.resize(6);
    rules.buildings[1].rows = {{7, 1}};
    rules.definitions = {{4}};
    rules.valid = {{7, 4}};
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(0, 0, "Palace", 1);
    culture.works.emplace_back(0, 0, "Gallery", 2);
    culture.works.emplace_back(0, 0, "Retained", 3);
    w.culture = &culture;
    w.GreatWorks(old).works = {{1, {{7, 0}}}, {0, {{7, 1}}}, {4, {{7, 2}}}};
    w.GreatWorks(old).extra = {{4, 7, 1}};
    w.GreatWorks(receiver).works = {{3, {{7}}}};
    std::array<BuildingDefinition, 6> defs{};
    defs[1].capital = true;
    defs[3].rules.prerequisite_district = 5;
    defs[4].rules.cost = 100;
    defs[5].rules.prerequisite_district = 7;
    w.capture_removes_district.insert(5);
    PlayerBuildingProduction player;
    player.build_buildings = {2, 1, 2, 3, 4, 5};
    BuildingProduction production{defs};
    production.player = &player;
    BuildingWork work;
    std::optional<BuildingCompletion> completion;
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance* city, auto*, Int) {
        if (step != FoundCity::Step::initialized) return;
        completion.emplace(city->buildings, 3);
        completion->work = &work;
        for (auto& d : defs) d.completion = &*completion;
        city->queue.effects.buildings = &production;
        city->has_city_build_ai = false;
    };
    std::vector<Int> constructed;
    std::vector<BuildingEvent> reports;
    work.game_constructed = [&](Int i, Int plot, bool built) {
        check(!built && plot == location, "transfer signal uses existing building");
        constructed.push_back(i);
    };
    work.revealed = [](Int) { return 2; };
    work.report = [&](BuildingEvent event, Int, Int, Int) { reports.push_back(event); };
    std::string order;
    w.effects.save_properties = [&](const GameCore::City::Instance& c) {
        order += 'S';
        return [&, name = c.name](GameCore::City::Instance& target) {
            check(target.name == name, "properties restored to recipient");
            order += 'P';
        };
    };
    w.effects.capital_notice = [&](Int to, Hash notice, PlotCoord site) {
        check(site == center, "capital notification site");
        if (to == 1 && notice == 0xfb03a583) order += 'T';
        if (to == 0 && notice == 0xf62e7eab) order += 'F';
    };
    w.effects.report_block = [&](GameCore::City::Instance&, Hash event, bool begin) {
        check(event == 0xe05ec908, "transfer report block");
        order += begin ? 'B' : 'E';
    };
    auto* city = w.Transfer(old, 1, cultural);
    check(city && order == "STFBPE" && std::ranges::find(f.steps, Step::city_ai) == f.steps.end(),
          "property capture, original capital notices, and report boundaries");
    check(&city->buildings.GetCity() == city && city->buildings.names.at(0).text.key == "Named",
          "restored building names with recipient binding");
    check(w.GreatWorks(successor).GetGreatWorkInSlot(1, 0) == 0 &&
          w.GreatWorks(receiver).GetGreatWorkInSlot(3, 0) == 1 &&
          w.GreatWorks(*city).GetGreatWorkInSlot(4, 0) == 2 && city->identity.great_works == 1 &&
          w.GreatWorks(*city).extra.at(0).count == 1, "palace, replaced, and retained Great Works");
    check(!city->buildings.HasBuilding(0) && city->buildings.GetEraCreated(0) == -1 &&
          city->buildings.GetEraCreated(2) == 3 && city->buildings.GetBuildingLocation(2) == location &&
          !city->buildings.HasBuilding(3) && !city->buildings.HasBuilding(5) &&
          constructed == std::vector<Int>{2, 4}, "replacement and prerequisite filtering");
    check(reports == std::vector{BuildingEvent::started, BuildingEvent::plot_progress, BuildingEvent::revealed,
                                BuildingEvent::started, BuildingEvent::plot_progress, BuildingEvent::revealed} &&
          city->buildings.IsPillaged(4) && city->queue.buildings_q8.at(4) > 0 && !f.gameplay.calls,
          "publish retained buildings and force pillage progress");
}

void captured_districts() {
    Fixture f;
    auto& w = f.world;
    f.create(1, {30, 10});
    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    w.improvements = &builder;
    builder.definitions.resize(1);
    PlotYield::Player viewer;
    for (Int player : {0, 1}) f.plots.players.slots[player] = {player, &viewer};
    builder.players[1].allowed.insert(0);
    Wonders::World terrain{builder};
    terrain.definitions[0] = {};
    std::array<ZoningDefinition, 7> types{};
    types[0].hash = PlotYield::city_center;
    types[0].internal = true;
    types[2].canal = true;
    types[4].hash = 0x62f1b509;
    types[4].internal = true;
    for (const auto& type : types) f.defs.districts.push_back({type.hash});
    DistrictConstruction::World sites{terrain, types};
    GameCore::Player::Districts source{types, std::vector<Int>(types.size())};
    GameCore::Player::Districts target{types, std::vector<Int>(types.size())};
    const std::array<Int, 7> builds{0, -1, 2, 3, 4, 5, 6};
    target.build_districts = builds;
    w.base_district[1] = 2;
    w.capture_removes_district.insert(3);
    const auto home = f.map.GetPlotIndex(center);
    GameCore::City::Districts from{source, f.plots, {}, home}, to{target, f.plots, {}, home};
    std::optional<DistrictConstruction::Construction> binding;
    std::optional<Wonders::Construction> wonders;
    std::array<BuildingDefinition, 2> definitions{};
    definitions[0].rules.wonder = true;
    definitions[0].requires_placement = true;
    BuildingProduction buildings{definitions};
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance* city, auto*, Int) {
        if (step != FoundCity::Step::initialized) return;
        binding.emplace(sites, *city);
        binding->Bind(city->key.owner == 0 ? from : to);
        wonders.emplace(terrain, *city);
        buildings.wonders = &*wonders;
        city->queue.effects.buildings = &buildings;
        city->queue.districts_q8.resize(types.size());
        city->queue.district_multipliers_q8.resize(types.size(), 256);
        city->queue.zoning_plots.resize(types.size(), -1);
    };
    auto& old = f.create();
    auto adjacent = [&](Int d) { return f.map.GetAdjacentPlot(center, d); };
    const auto setup = [&](Int d, Int type, bool complete = true) {
        auto* result = binding->Create(adjacent(d)->location, type, complete, false);
        check(result != nullptr, "source district");
        return result;
    };
    auto* canal = setup(0, 1);
    const auto canal_id = canal->GetID();
    canal->SetCost(96);
    Int old_garrison = 25, old_outer = 8;
    TurnDistrict old_damage{73, old_garrison, old_outer};
    canal->combat = &old_damage;
    setup(1, 3);
    setup(2, 4);
    setup(3, 4);
    setup(4, 6, false);
    old.buildings.SetBuildingLocation(0, adjacent(2)->index, &buildings);
    const auto* farm = adjacent(5);
    builder.SetImprovementType(farm, 0, 0, -1, false);
    f.plots.plots.at(farm->index).pillaged = true;
    Int new_garrison = 0, new_outer = 0;
    TurnDistrict new_damage{99, new_garrison, new_outer};
    new_damage.garrison_max = 20;
    new_damage.outer_max = 10;
    sites.set_complete = [&](DistrictWork& d, bool complete, bool notify) {
        if (d.GetType() == 2) {
            check(complete && !notify, "district created complete without completion notification");
            d.combat = &new_damage;
        }
    };
    std::string order;
    builder.destroyed = [&](const GameCore::Map::IInstance::Plot& p, Int owner, Int type, bool pillaged) {
        check(p.index == farm->index && owner == 0 && type == 0 && pillaged, "remove live improvement");
        order += 'R';
    };
    builder.constructed = [&](const GameCore::Map::IInstance::Plot&, const GameCore::ImprovementInitializationParameters& params) {
        check(int(params.m_eBuilder) == 1 && params.m_bFromCityTransfer && int(params.m_eDirection) == -1, "transferred improvement parameters");
        order += 'B';
    };
    const auto key = old.key;
    w.effects.displace = [&](GameCore::Player::ComponentID id, PlotCoord) {
        if (id.GetType() == 0x46) order += 'I';
        if (id.GetType() == 3 && id.GetID() == canal_id) order += w.Find(key) ? 'D' : 'A';
    };
    w.effects.place_district = [&](GameCore::City::Instance&, DistrictWork& d) {
        if (d.GetType() != 2) return;
        check(d.GetCost() == 96 && !d.IsPillaged() && !new_garrison, "placement before defense damage");
        order += 'P';
    };
    auto* result = w.Transfer(old, 1, CityTransfer::combat);
    check(result && from.districts.empty() && to.districts.size() == 3 && order == "RDIAPB",
          "displacement before and after source removal, then district and improvement placement");
    check(new_garrison == 20 && new_outer == 8 && to.GetDistrict(2)->plot == adjacent(0)->index &&
          (f.cities.plots.at(adjacent(0)->index).valid_domains & 1) &&
          (f.cities.plots.at(home).valid_domains & 1), "base replacement, capped damage and navigable canal");
    check(f.plots.plots.at(adjacent(2)->index).wonder == 0 && !to.GetDistrictAt(adjacent(3)->index) &&
          !to.GetDistrict(6) && !to.GetDistrict(3), "retain only completed wonder and transferable districts");
    check(f.plots.plots.at(farm->index).pillaged && f.cities.plots.at(farm->index).improvement_owner == 1 &&
          builder.players[0].Plots().empty() && std::ranges::equal(builder.players[1].Plots(), std::vector<Int>{farm->index}),
          "live builder ownership and pillage restoration");
}

void capture_religion() {
    Fixture f;
    auto& old = f.create();
    f.create(1, {25, 10}).faith.majority = 2;
    const auto adjacent = f.map.GetAdjacentPlotLocation(center, 3);
    auto& unit = f.grants.State(2).units.try_emplace(78, GameCore::Unit::Instance{2, 0, 78}).first->second;
    f.grants.occupants.AddUnit({PlayerTypes(2), 78, ComponentID::UNIT}, adjacent, 4, f.map);
    f.turns.players[2].valid = true;
    Test::UnitAmountFixture live{f.cities, unit};
    auto effect = Test::CreateAmount<GameEffects::Effects::AdjustCityReligionOnCapture>(live, nullptr);
    unit.SetDominantOnConquer(true);
    check(!effect->Apply(live.subject, 0) && !unit.IsDominantOnConquer(), "missing Enable clears");
    live.definition->arguments = {{"Enable", "true"}};
    check(effect->Initialize(live.params) && !effect->Apply(live.subject, 0) && unit.IsDominantOnConquer() &&
          !effect->SupportsRemove() && !effect->Remove(live.subject, 0) && unit.IsDominantOnConquer(),
          "dominance persists despite false Apply and Remove");
    const Int expected = 2 * old.faith.PressureNeededForMajority(2);
    auto* result = f.world.Transfer(old, 1, CityTransfer::combat);
    check(result && !result->faith.entries.empty() && result->faith.entries.back().m_eReligion == GameCore::ReligionTypes(2) &&
          result->faith.entries.back().m_xPressure.raw == expected && !f.gameplay.calls,
          "live adjacent third-party unit changes captured religion without an injected predicate");
}

void pressure_and_failure() {
    Fixture f;
    auto& old = f.create();
    auto& recipient = f.create(1, {25, 10});
    recipient.faith.majority = 2;
    const auto adjacent = f.map.GetAdjacentPlotLocation(center, 1);
    f.grants.occupants.AddUnit({PlayerTypes(0), 77, ComponentID::UNIT}, adjacent, 3, f.map);
    f.grants.occupants.AddUnit({PlayerTypes(2), 78, ComponentID::UNIT}, adjacent, 4, f.map);
    f.grants.occupants.AddUnit({PlayerTypes(1), 79, ComponentID::UNIT}, adjacent, 4, f.map);
    std::vector<Hash> visited;
    f.world.effects.dominant = [&](GameCore::Player::ComponentID unit) {
        visited.push_back(unit.GetID());
        return unit.GetID() == 78;
    };
    const Int expected = 2 * old.faith.PressureNeededForMajority(2);
    auto* next = f.world.Transfer(old, 1, cultural);
    const auto& rows = next->faith.entries;
    check(visited == std::vector<Hash>{77, 78} && rows.back().m_eReligion == GameCore::ReligionTypes(2) &&
          rows.back().m_xPressure.raw == expected, "first adjacent dominant unit doubles required pressure");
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
    GameCore::Player::Diplomacy relations;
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
    city.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(2), true}};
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

void captured_rules() {
    Fixture f;
    auto& w = f.world;
    auto& c = f.create();
    c.identity.original_owner = 1;
    SetOwnerBeforeOccupation(c, 2);
    SetLiberator(c, 3);
    check(GetOriginalOwner(c) == 1 && GetLiberator(c) == 3 && !IsOriginalCapital(c),
          "liberator independent of owner, former owner and founder");
    auto& d = w.diplomacy[0];
    d.SetOccupyingOriginalCity(-1, true);
    d.SetOccupyingOriginalCity(64, true);
    d.SetOccupyingOriginalCity(1, true);
    d.ChangeNumCitiesLiberated(1, INT32_MAX);
    d.ChangeNumCitiesLiberated(1, 1);
    d.ChangeNumCitiesRazed(2, -1);
    check(d.IsOccupyingOriginalCity(1) && d.GetNumCitiesLiberated(1) == INT32_MIN &&
          d.GetNumCitiesRazed(2) == -1 && !d.GetNumCitiesRazed(1), "independent signed counters");
    GameCore::Player::Diplomacy p;
    d.relations = &p;
    check(w.CanRaze(c) && !w.CanRaze(c, 1) && !w.CanRaze(c, 2), "original and previous cannot raze");
    p.allied[1] = true;
    check(!w.CanRaze(c, 3), "alliance checks the current owner even for a supplied player");
    p.allied[1] = false;
    p.allied[2] = true;
    check(!w.CanRaze(c), "allied with previous");
    p.allied[2] = false;
    c.original_capital = true;
    check(IsOriginalCapital(c) && !w.CanRaze(c), "major original capital protected");
    f.turns.players[1].major = false;
    check(w.CanRaze(c), "minor original capital");
    f.config.slots[1].level = Simulation::Religion::minor_level;
    f.turns.players[1].valid = true;
    check(!w.CanLiberateCityTo(0, 0, false) && !w.CanLiberateCityTo(0, free_id, false) &&
          w.CanLiberateCityTo(0, 1, false), "liberation requires another major or minor");
    p.at_war[1] = true;
    check(!w.CanLiberateCityTo(0, 1, false), "cannot liberate to an enemy");
    f.turns.players[1].alive = false;
    f.turns.players[1].human = true;
    check(w.CanLiberateCityTo(0, 1, false) && !w.CanLiberateCityTo(0, 1, true),
          "eliminated human excluded in play by cloud");
    f.turns.players[1].alive = true;
    w.rules.raze_any_city = true;
    check(w.CanRaze(c, 1), "unrestricted razing bypasses all other rules");
    auto& rules = w.city_rules[1];
    check(rules.CityPopulationAfterConquest(1, w.rules) == 1 &&
          rules.CityPopulationAfterConquest(7, w.rules) == 5, "float retention and minimum");
    {
        CityTransfer::Player recipient{w, 1};
        Roster roster{recipient};
        f.game.player_to_index[1] = f.game.player_to_id[1] = f.game.players[1].id = 1;
        f.turns.players[1].valid = true;
        Modifiers::Events::Objects objects{f.cities, f.plots, {}};
        auto subject = objects.MakeObject(f.game.GetPlayer(1));
        Test::YieldEffectFixture args{};
        auto effect = Test::CreateAmount<GameEffects::Effects::AdjustPopulationAfterConquest>(args, "40.5", "Percent");
        check(effect->Apply(subject, 0) && effect->Remove(subject, 0) && !w.city_rules[0].population_after_conquest,
              "only the recipient receives the override");
    }
    check(rules.CityPopulationAfterConquest(3, w.rules) == 1 &&
          rules.CityPopulationAfterConquest(7, w.rules) == 2, "zero leaves override unchanged");
    c.city.population = 7;
    w.state(c).outer_damage = 32;
    w.state(c).garrison_damage = 190;
    w.rules.center_hit_points = 201;
    PlayerBuildingProduction buildings;
    buildings.urban_defenses = 50;
    rules.buildings = &buildings;
    auto* result = w.Transfer(c, 1, CityTransfer::combat);
    check(result && w.state(*result).garrison_damage == 100 && w.state(*result).outer_damage == 32 &&
          result->city.population == 2 && result->identity.GetMartialLawTarget() == 0,
          "combat transfer applies damage and population rules before disposition");
}

void keep_branches() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& d = w.diplomacy[0];
    auto& activation = w.state(c).activation;
    Destroy h{w};
    Destroy::Request request{4};
    Destroy::SetParameters(2, request);
    check(request.type == 4 && request.directive == 2 && w.GetAliveFreeCityIDs().front() == free_id,
          "directive setter and free city roster");
    check(!d.CanEnforceBorders() && !w.ExpelForeignUnitsFromTerritory(0, 5), "unrestricted borders");
    d.enforce_borders = true;
    GameCore::Player::Diplomacy p, visitor;
    d.relations = &p;
    w.diplomacy[1].relations = &visitor;
    visitor.open_borders_from[0] = -1;
    w.diplomacy[free_id].permanent[0] = true;
    std::vector<Int> expelled;
    w.effects.expel_territory = [&](Int player, Int territory, Int reason, std::optional<PlotCoord> location) {
        check(territory == 0 && reason == 5 && location == init::invalid, "expulsion details");
        expelled.push_back(player);
        return player == 2;
    };
    check(d.CanEnforceBorders() && !w.ExpelForeignUnitsFromTerritory(0, 5) &&
          expelled == std::vector<Int>{2, 3}, "alive iteration order and last result");
    f.turns.players[3].alive = false;
    check(w.ExpelForeignUnitsFromTerritory(0, 5) && expelled.back() == 2, "skip no longer living players");
    SetOwnerBeforeOccupation(c, 1);
    SetLastTransferType(c, CityTransfer::combat);
    f.turns.players[1].valid = true;
    h.Start(c, request);
    check(!w.IsOccupied(c, true) && d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::occupied,
          "peace clears occupation but sets diplomacy cache");
    w.SetOccupied(c, true);
    f.turns.players[1].alive = false;
    d.SetOccupyingOriginalCity(1, false);
    p.at_war[1] = true;
    h.Start(c, request);
    check(w.IsOccupied(c, true) && !d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::last_occupied,
          "defeated owner leaves occupation untouched");
    w.rules.occupied_forever = true;
    h.Start(c, request);
    check(!w.IsOccupied(c, true) && d.IsOccupyingOriginalCity(1) && f.steps.back() == Step::occupied,
          "defeated player is no longer a valid war target");
    w.rules.occupied_forever = false;
    SetOwnerBeforeOccupation(c, free_id);
    h.Start(c, request);
    check(f.steps.back() == Step::last_occupied, "Free Cities owner");
    const auto size = expelled.size();
    c.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(2), false}};
    SetLastTransferType(c, rejected);
    h.Start(c, request);
    check(expelled.size() == size && c.identity.accumulated.size() == 1, "rejection keep skips occupation");
    activation.SetJustConqueredFrom(1);
    activation.SetJustRebelledFrom(2);
    h.Start(c, {4, -7});
    check(f.steps.back() == Step::command && activation.GetJustConqueredFrom() == -1 &&
          activation.GetJustRebelledFrom() == -1, "unknown directive still runs prefix");
    f.game.lists.free.clear();
    request.directive = Int(0xaac25ec0u);
    check(h.CanStart(&activation, request) && !h.CanStart(&activation, {4, 4}),
          "hash Reject bypasses numeric-only guard");
    activation.SetJustRebelledFrom(2);
    h.Start(c, request);
    check(activation.GetJustRebelledFrom() == -1 && w.Find(c.key) == &c, "no living free city");
    f.game.lists.free = {free_id};
    h.Start(c, request);
    check(f.only(free_id).identity.HasBeenRejectedByPlayer(0), "hash Reject transfer");
}

void base_destroy_commands() {
    Fixture f;
    auto& w = f.world;
    auto& c = f.create();
    auto& activation = w.state(c).activation;
    Destroy handler{w};
    activation.SetJustConqueredFrom(1);
    check(handler.BaseCanStart(nullptr, {}) && handler.BaseCanStart(&activation, {0, 4}) &&
          !handler.CanStart(&activation, {0, 4}), "base handler has no rebellion gate");
    activation.SetJustRebelledFrom(2);
    handler.BaseStart(c, {});
    check(activation.GetJustConqueredFrom() == 1 && f.steps.empty(), "missing parameters skip base start");
    handler.BaseStart(c, {0, 4});
    check(activation.GetJustConqueredFrom() == -1 && activation.GetJustRebelledFrom() == 2 &&
          f.steps == std::vector{Step::command} && w.Find(c.key) == &c, "unknown base Reject runs prefix only");
    SetOwnerBeforeOccupation(c, free_id);
    SetLastTransferType(c, cultural);
    c.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(42), false}};
    c.identity.turns = 77;
    handler.BaseStart(c, {0, 2});
    check(f.steps.back() == Step::occupied && w.diplomacy[0].IsOccupyingOriginalCity(free_id) &&
          c.identity.accumulated.size() == 1 && c.identity.turns == 77,
          "base Keep treats living Free Cities as ordinary and omits loyalty handling");
    SetLastTransferType(c, rejected);
    handler.BaseStart(c, {0, 0x029a5a40});
    check(f.steps.back() == Step::command, "rejected transfer skips occupation");
    SetOwnerBeforeOccupation(c, 1);
    f.turns.players[1].alive = false;
    SetLastTransferType(c, CityTransfer::combat);
    handler.BaseStart(c, {0, 2});
    check(f.steps.back() == Step::last_occupied, "dead owner selects last occupied");
    handler.BaseStart(c, {0, Int(0x880500fc)});
    check(w.diplomacy[0].GetNumCitiesRazed(1) == 1 && !w.Find({0, first}) && !f.gameplay.calls,
          "base raze updates previous owner and destroys city");
}

void liberation_commands() {
    for (bool base : {false, true}) for (Hash directive : {0u, 0x648b5609u, 1u, 0x33ada40cu}) {
        Fixture f;
        auto& w = f.world;
        auto& c = f.create();
        c.identity.original_owner = 1;
        SetOwnerBeforeOccupation(c, 2);
        SetLastTransferType(c, CityTransfer::combat);
        c.city.population = 7;
        w.state(c).activation.SetJustConqueredFrom(2);
        w.state(c).outer_damage = 55;
        const Int target = directive == 0 || directive == 0x648b5609 ? 1 : 2;
        f.turns.players[2].major = false;
        std::string order;
        auto unsubscribe = f.game.GetSignals().city_transferred.Subscribe([&](const GameCore::City::Instance* city, Int id, Hash type) {
            check(type == liberation, "transfer includes the original request type");
            check(city == &c && city->GetOwner() == 0 && id == target, "transfer signals before ownership changes");
            order += 'S';
        });
        w.effects.expel_territory = [&](Int player, Int territory, Int reason, std::optional<PlotCoord> where) {
            check(player == 0 && territory == 1 && reason == 2 && !where, "liberation territory expulsion");
            order += 'T';
            return true;
        };
        w.effects.expel_tile = [&](Int player, Int reason, PlotCoord where, bool flag) {
            check(player == 0 && reason == 2 && where == center && !flag, "return tile expulsion");
            order += 'P';
        };
        w.effects.signal = [&](Step step, GameCore::City::Instance& city, Int value) {
            if (step == Step::destroying) {
                check(city.IsDelayedDeath() && w.state(city).IsTransferring(),
                      "death and transfer flags precede the destruction signal");
            }
            if (step == Step::transferring) {
                check(value == target && w.state(city).activation.GetJustConqueredFrom() == -1,
                      "decision marker cleared before transfer");
                order += 'X';
            }
            if (step == Step::liberated) {
                check(value == 0 && GetLiberator(city) == (base ? -1 : 0) && !w.IsOccupied(city, true) &&
                      GetOwnerBeforeOccupation(city) == target && w.diplomacy[0].GetNumCitiesLiberated(target) == 1,
                      "liberation observer sees completed changes");
                order += 'L';
            }
        };
        w.effects.report = [&](Hash event, const GameCore::City::Instance&, Int) {
            if (event == 0x29115d4a) order += 'R';
        };
        if (base) Destroy{w}.BaseStart(c, {4, Int(directive)});
        else Destroy{w}.Start(c, {4, Int(directive)});
        auto& result = f.only(target);
        unsubscribe();
        check(order == (target == 1 ? "SXTLR" : "SXPLR") && GetOriginalOwner(result) == 1 &&
              result.city.population == 7 && !w.state(result).outer_damage &&
              GetLastTransferType(result) == liberation && result.identity.loyalty_q8 == 25600 &&
              !w.Find({0, first}), "numeric and hash liberation paths");
    }
}

void removal() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(center));
    const auto key = c.key;
    check(tile.yield_effect && w.RemovePlotYields(tile) && !tile.yield_effect && !w.RemovePlotYields(tile),
          "yield effect removed once");
    f.cities.SetPurchasedByCity(center, 0, first);
    std::vector<Int> removed;
    f.cities.yield_destroyed = [&](const FoundCity::PlotYieldEffect& effect) { removed.push_back(effect.plot); };
    w.Clear({0, 66});
    check(removed.empty(), "clearing a different city has no effect");
    w.Clear(key);
    check(removed.size() == 7 && std::ranges::is_sorted(removed, std::greater<>{}) &&
          f.cities.PlotModifiers().GetCollection().empty() && !tile.purchased, "clear effects and owners in reverse plot order");
    f.cities.SetPurchasedByCity(center, 0, first);
    tile.improvement = 5;
    tile.improvement_owner = 1;
    std::vector<Hash> events;
    w.effects.removed = [&](Hash hash, WorkerCityID id, PlotCoord location) {
        check(id == key && location == center && !c.identity.location.IsValid() &&
              tile.purchased == key && tile.improvement == -1, "reports before territory release");
        events.push_back(hash);
    };
    w.Remove(c);
    check(events == std::vector<Hash>{0x1d355e83, 0x53f22816} && !tile.purchased && !tile.working &&
          !tile.city && !c.center_complete, "placement removal");
    w.DestroyCity(nullptr, false);
    w.DestroyCity(&c, true);
    check(!w.Find(key), "null-safe manager destruction");
}

void conquest_requirements() {
    namespace req = Simulation::Requirements;
    Fixture f;
    auto& p = f.source;
    check(!p.EditCapitalCity() && p.GetNextCapturedCityID() == UINT32_MAX &&
          p.GetNextRebelledCityID() == UINT32_MAX && p.GetNumOriginalCities() == 0 &&
          p.GetNumCapturedCityStates() == 0, "empty city roster");
    auto& a = f.create(0, center, true);
    auto& b = f.create(0, {6, 5});
    auto& c = f.create(1, {19, 11});
    auto& d = f.create(2, {4, 12});
    auto& act_a = f.world.state(a).activation;
    auto& act_b = f.world.state(b).activation;
    act_a.SetJustConqueredFrom(0);
    act_b.SetJustConqueredFrom(1);
    act_b.SetJustRebelledFrom(0);
    check(p.EditCapitalCity() == &a && p.GetNextCapturedCityID() == a.GetID() &&
          p.GetNextRebelledCityID() == b.GetID() && p.GetNumOriginalCities() == 2,
          "native slot order and independent pending flags");
    act_a.SetJustConqueredFrom(-1);
    act_b.SetJustRebelledFrom(-1);
    check(p.GetNextCapturedCityID() == b.GetID() && p.GetNextRebelledCityID() == UINT32_MAX,
          "advance pending capture and clear rebellion");
    for (Int id : {0, 1, 2, 3, 4, 5, 6}) f.turns.players[id].valid = true;
    f.config.slots[4].level = Simulation::Religion::minor_level;
    f.config.slots[0].team = f.config.slots[1].team = 7;
    f.config.slots[2].team = 8;
    f.config.slots[3].team = 9;
    f.game.players[0].id = 0;
    f.game.players[1].id = 1;
    f.game.EditTeamPlayers(GameCore::TeamTypes(7)) = {&f.game.players[0], &f.game.players[1]};
    a.identity.original_owner = 3;
    b.identity.original_owner = 6;
    check(!p.GetNumOriginalCities() && !p.GetNumCapturedCityStates(), "major and barbarian excluded");
    a.identity.original_owner = free_id;
    check(p.GetNumCapturedCityStates() == 1, "free cities pass the native exclusion test");
    a.identity.original_owner = 0;
    c.identity.original_owner = d.identity.original_owner = 4;
    auto& signals = f.game.GetSignals();
    const auto context = std::make_shared<req::ModifierObject>(11);
    const auto subject = std::make_shared<req::ModifierObject>(12);
    const auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    Modifiers::ModifierArguments args{{"CityStatesConquered", "1.9"}};
    req::ConquestQueries queries{f.world,
        [&](const auto& obj) { return obj == context; },
        [&](const auto& obj) -> std::optional<Int> { if (obj == subject) return 0; return {}; },
        [&](const auto& obj) -> std::optional<Int> { if (obj == subject) return 7; return {}; },
        [&](const auto&) { return GameEffects::ArgumentProcessor(args, {}); }};
    GameEffects::RequirementSystem system;
    check(!queries.Register(system, 8, "other") &&
          queries.Register(system, 1, "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES") &&
          queries.Register(system, 2, "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES"), "conquest registry");
    {
        GameEffects::Requirements::PlayerConqueredXCityStates player{queries};
        GameEffects::Requirements::TeamConqueredXCityStates team{queries};
        check(player.Initialize({def, {}, subject}) && team.Initialize({def, context, {}}) &&
              player.Test() == GameEffects::RequirementState::NotMet && team.Test() == GameEffects::RequirementState::NotMet, "missing interfaces");
        const req::Parameters params{def, context, subject};
        check(player.Initialize(params) && player.Test() == GameEffects::RequirementState::NeverMet &&
              team.Initialize(params) && team.Test() == GameEffects::RequirementState::NeverMet, "no city-states ever alive");
        f.game.lists.ever_minors = {4};
        check(player.Initialize(params) && player.Test() == GameEffects::RequirementState::NotMet, "Q8 threshold");
        args[0].value = "2";
        check(team.Initialize(params) && team.Test() == GameEffects::RequirementState::NotMet, "only one teammate meets count");
        b.identity.original_owner = 4;
        player.OnCityConquered(3, &d);
        team.OnCityConquered(3, &d);
        signals.city_conquered.Emit(0, &a);
        check(!team.IsMet() && !player.IsMet(), "unrelated team and major origin ignored");
        signals.city_conquered.Emit(3, &b);
        check(player.IsMet() && team.IsMet(), "new owner and team see the capture");
        b.identity.original_owner = 6;
        team.OnCityCeded(3, &b);
        player.OnCityConquered(3, &b);
        check(player.IsMet() && team.IsMet(), "barbarian capture ignored");
        signals.city_ceded.Emit(1, &d);
        check(!team.IsMet() && player.IsMet(), "cession invalidates only team via prior owner");
        player.OnCityConquered(0, &d);
        check(!player.IsMet(), "old owner invalidated on conquest");
        b.identity.original_owner = 4;
        signals.city_returned.Emit(3, &c);
        check(team.IsMet() && !player.IsMet(), "return invalidates only current team");
        f.game.lists.teams.clear();
        team.OnCityReturned(0, &d);
        check(!team.IsMet() && team.Test() == GameEffects::RequirementState::NotMet, "team roster missing");
        args.clear();
        check(player.Initialize(params) && player.IsMet(), "default threshold zero");
    }
    check(signals.city_conquered.Empty() && signals.city_ceded.Empty() && signals.city_returned.Empty() &&
          !f.gameplay.calls && !f.map_random.calls, "destruction drops all subscriptions without RNG");
}

void building_replacements() {
    Fixture f;
    auto& world = f.world;
    auto& city = f.create();
    auto& other = f.create(0, {6, 5});
    auto& third = f.create(0, {19, 11});
    auto& foreign = f.create(1, {4, 12});
    auto& local = world.GreatWorks(city);
    auto& second = world.GreatWorks(other);
    auto& last = world.GreatWorks(third);
    auto& outsider = world.GreatWorks(foreign);
    Relics::Rules slots;
    slots.buildings.resize(3);
    slots.definitions = {{4}};
    slots.valid = {{7, 4}};
    Relics::Culture culture{f.gameplay, slots};
    culture.works.emplace_back(0, 0, "First", 1);
    culture.works.emplace_back(0, 0, "Second", 1);
    world.culture = &culture;
    city.buildings.entries.resize(3);
    city.queue.construction_plots.assign(3, -1);
    city.queue.buildings_q8.assign(3, 0);
    const auto site = static_cast<std::int16_t>(f.map.GetPlotIndex(center));
    city.buildings.entries[0] = {site, 1, true};
    local.works = {{0, {{7, 0}, {7}, {7, 1}}}};
    local.extra = {{0, 7, 1}, {2, 7, 9}};
    second.works = last.works = outsider.works = {{0, {{7}}}};
    std::array<BuildingDefinition, 3> defs{};
    BuildingWork work;
    work.center = site;
    BuildingCompletion completion{city.buildings, 2};
    completion.work = &work;
    for (auto& def : defs) def.completion = &completion;
    BuildingProduction production{defs};
    PlayerBuildingProduction player;
    BuildingTraits traits;
    traits.civilization = std::span<const Int>{};
    player.SetCanEverConstruct(defs, traits);
    world.city_rules[0].buildings = &player;
    production.player = &player;
    production.great_works = &local;
    production.slot_rules = &slots;
    city.queue.effects.buildings = &production;
    auto other_defs = defs;
    BuildingCompletion other_completion{other.buildings, 2};
    BuildingWork other_work;
    other_completion.work = &other_work;
    for (auto& def : other_defs) def.completion = &other_completion;
    BuildingProduction other_production{other_defs};
    other_production.player = &player;
    other_production.great_works = &second;
    other_production.slot_rules = &slots;
    other.queue.effects.buildings = &other_production;
    other.queue.entries = {{{ProductionKind::building, 0}}};
    other.queue.buildings_q8.assign(3, 44);
    other.queue.construction_plots.assign(3, -1);
    BuildingOverrides changes{world, 0, defs, traits};
    const Int links[] = {0, -1, 1};
    defs[1].replaces = {links, 2};
    defs[2].replaces = {links + 2, 1};
    check(BuildingOverrides::AreSameOrReplacement(defs, -1, -1) &&
          BuildingOverrides::AreSameOrReplacement(defs, 0, 1) &&
          BuildingOverrides::AreSameOrReplacement(defs, 1, 0) &&
          !BuildingOverrides::AreSameOrReplacement(defs, 0, 2) &&
          !BuildingOverrides::AreSameOrReplacement(defs, -1, 1) &&
          !BuildingOverrides::AreSameOrReplacement(defs, 1, 3), "only direct replacement links count");
    const std::string types[]{"BUILDING_A", "BUILDING_B", "BUILDING_B"};
    GameEffects::Effects::AdjustPlayerValidBuilding effect{types, [&](Int id) -> BuildingOverrides& {
        check(id == 0, "target player");
        return changes;
    }};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"BuildingType", "building_b"}};
    check(effect.GetTypeName() == "EFFECT_ADJUST_PLAYER_VALID_BUILDING" &&
          effect.Initialize(definition) && effect.building == -1 && effect.base == -1 &&
          effect.Apply(changes) && changes.replacements.empty(), "unknown building is a successful no-op");
    definition->arguments = {{"BuildingType", "BUILDING_B"}, {"BuildingTypeToReplace", "BUILDING_A"}};
    const GameEffects::ArgumentProcessor args(definition, {});
    check(effect.GetDefinitionIndex(args, "missing", -5) == -5 &&
          effect.GetDefinitionIndex(args, "BuildingType", -5) == 1 && effect.Initialize(definition) &&
          effect.building == 1 && effect.base == 0, "first exact match by building type");
    Modifiers::Events::Objects objects{f.cities, f.plots, {}};
    f.game.players[0].id = 0;
    f.turns.players[0].valid = true;
    auto subject = objects.MakeObject(&f.game.players.at(0));
    check(!effect.Apply(objects.MakeObject(&city)) && !effect.Remove({}), "reject non-player subjects");
    using Pair = BuildingOverrides::Pair;
    check(BuildingOverrides::Conflicts({0, 1}, {0, 2}) &&
          BuildingOverrides::Conflicts({0, 1}, {2, 1}) &&
          !BuildingOverrides::Conflicts({0, 1}, {0, 1}) &&
          !BuildingOverrides::Conflicts({0, 1}, {1, 0}), "one matching side blocks an override");
    GameCore::Game::HeroesManager heroes{world.pressure};
    f.grants.hero_manager = &heroes;
    std::string trace;
    std::string name = "unchanged";
    SetBuildingNameOverride(city.buildings, -1, "invalid");
    check(!GetBuildingNameOverride(city.buildings, -1, name) && city.buildings.names.empty() &&
          !GetBuildingNameOverride(city.buildings, 0, name) && name == "unchanged", "no name override");
    SetBuildingNameOverride(city.buildings, 0, "first");
    city.buildings.names.push_back({0, {"second"}});
    SetBuildingNameOverride(city.buildings, 0, "third");
    check(GetBuildingNameOverride(city.buildings, 0, name) && name == "first" &&
          city.buildings.names.back().text.key == "third", "read first override, edit last");
    SetBuildingNameOverride(city.buildings, 0, "");
    SetBuildingNameOverride(city.buildings, 2, "");
    check(city.buildings.names.size() == 2 && GetBuildingNameOverride(city.buildings, 2, name) &&
          name.empty(), "empty name erases a match but still inserts a missing key");
    heroes.name_override = [&](GameCore::City::Instance& target, Int after, Int hero) {
        check(&target == &city && hero == 4 && after == 1 &&
              city.buildings.HasBuilding(1) && local.GetGreatWorkInSlot(1, 0) == -1,
              "hero hook runs after slot creation and before relocation");
        SetBuildingNameOverride(target.buildings, after, "renamed");
        trace += 'H';
    };
    changes.report = [&](Hash event, Int owner) {
        check(event == 0xa8dbf775 && owner == 0, "replacement event");
        trace += 'R';
    };
    heroes.OnCityBuildingOverrideAdded(city, 0, 1);
    city.properties[0x64a77ab9].Set(-1);
    heroes.OnCityBuildingOverrideAdded(city, 0, 1);
    city.properties[0x64a77ab9].Set(4);
    heroes.OnCityBuildingOverrideAdded(city, 1, 2);
    changes.OnCityBuildingOverrideAdded(city, 0, 1);
    heroes.enabled = true;
    changes.OnCityBuildingOverrideRemoved(city, 0, 1);
    changes.RelocateBuildingGreatWorks(city, {});
    changes.AddBuildingReplacementOverride(-1, 1);
    changes.AddBuildingReplacementOverride(0, -1);
    changes.ReplaceBuilding(city, 0, 1);
    check(trace.empty() && city.buildings.HasBuilding(0) && changes.replacements.empty(),
          "invalid override and mismatched effective building leave city intact");
    check(effect.Apply(subject), "apply valid building effect");
    check(GetBuildingNameOverride(city.buildings, 1, name) && name == "renamed", "successor name");
    check(trace == "HR" && player.GetBuildBuilding(0) == 1 && !player.CanEverConstruct(0) &&
          !city.buildings.HasBuilding(0) && city.buildings.GetBuildingLocation(1) == site &&
          city.buildings.GetEraCreated(1) == 2 && !city.buildings.IsPillaged(1),
          "rebuild completed building with current era and no damage");
    check(other.queue.IsEmpty() && !other.queue.buildings_q8[0], "old unfinished order removed");
    check(local.GetNumGreatWorkSlots(1) == 1 && local.GetGreatWorkInSlot(1, 0) == 0 &&
          local.GetExtraGreatWorkSlots(1, 7) == 1 && !local.GetNumGreatWorkSlots(0) &&
          second.GetGreatWorkInSlot(0, 0) == 1 && last.GetGreatWorkInSlot(0, 0) == 1 &&
          outsider.GetGreatWorkInSlot(0, 0) == -1, "local first then every eligible sister city");
    changes.AddBuildingReplacementOverride(0, 2);
    changes.AddBuildingReplacementOverride(2, 1);
    check(changes.replacements == std::vector<Pair>{{0, 1}} && trace == "HR", "conflicts skip report");
    changes.AddBuildingReplacementOverride(0, 1);
    changes.RemoveBuildingReplacementOverride(0, 1);
    check(changes.replacements == std::vector<Pair>{{0, 1}} && trace == "HRRR" &&
          player.GetBuildBuilding(0) == 1, "identical overrides expire one at a time");
    check(effect.Remove(subject) && effect.Remove(changes), "remove valid building effect");
    check(changes.replacements.empty() && trace == "HRRRRR" && player.CanEverConstruct(0) &&
          city.buildings.HasBuilding(1) && !city.buildings.HasBuilding(0) && !f.gameplay.calls,
          "replacement checks current mapping of the outgoing type, unmatched removal still reports");
    player.build_buildings = {1, 2, 2};
    changes.ReplaceBuilding(city, 1, 2);
    check(city.buildings.HasBuilding(2) && local.GetExtraGreatWorkSlots(2, 7) == 10,
          "replace moves the saved slot count to the target's existing bonus");
}

void building_and_district_cleanup() {
    Fixture f;
    auto& city = f.create();
    const Int site = f.map.GetPlotIndex(center);
    std::array<BuildingDefinition, 2> definitions{};
    BuildingProduction production{definitions};
    city.queue.effects.buildings = &production;
    BuildingCompletion completion{city.buildings, 1};
    BuildingWork work;
    completion.work = &work;
    std::vector<Int> removed;
    work.removing = [&](Int i, Int plot, bool complete) {
        check(city.buildings.HasBuilding(i) && complete && plot == site, "pre-removal building signal");
        removed.push_back(i);
    };
    for (Int i : {0, 1}) {
        definitions[i].completion = &completion;
        city.buildings.entries[i] = {static_cast<std::int16_t>(site), 2, true};
    }
    f.world.GreatWorks(city).works = {{1, {{7, 3}}}};
    f.world.RemoveAllBuildings(city);
    f.world.RemoveAllBuildings(city);
    check(removed == std::vector<Int>{0, 1} && city.buildings.entries.size() == 2 &&
          city.buildings.GetEraCreated(0) == -1 && !city.buildings.IsPillaged(1) &&
          f.world.GreatWorks(city).works.empty(), "remove in definition order with slot cleanup");

    std::array<ZoningDefinition, 2> types{};
    types[1].canal = true;
    GameCore::Player::Districts player{types, {1, 2}};
    PlotYield::DistrictState a{0}, b{1};
    DistrictWork first_work{a, site}, second_work{b, site + 1};
    GameCore::City::Districts districts{player, f.plots, {&first_work, nullptr, &second_work}};
    city.queue.effects.districts = &districts;
    f.cities.plots[site + 1].SetDomainValid(1, true);
    removed.clear();
    f.world.effects.destroy_district = [&](GameCore::City::Instance&, Int plot) { removed.push_back(plot); };
    f.world.DestroyAll(city);
    check(districts.districts.empty() && first_work.marked_for_delete && second_work.marked_for_delete &&
          removed == std::vector<Int>{site + 1, site} && !(f.cities.plots[site + 1].valid_domains & 1),
          "district destruction walks backwards, dropping unresolved IDs");

    removed.clear();
    for (bool initialized : {false, true}) {
        f.game.initialized = initialized;
        auto heap = std::make_unique<GameCore::City::Instance>(WorkerCityID{0, 0x30007},
            f.grants.State(0).religion, FoundCity::CityConstruction{.world = &f.cities});
        heap->buildings.entries = {{static_cast<std::int16_t>(site)}};
        heap->queue.effects.buildings = &production;
        auto* subject = heap.get();
        work.removing = [&](Int i, Int, bool) {
            check(subject->archive.variables.back().name == "m_kCitizens",
                  "buildings unregistered before live callback");
            removed.push_back(i);
        };
        heap.reset();
        check(removed.size() == std::size_t(initialized),
              "only initialized games remove buildings on deletion");
        removed.clear();
    }
    work.removing = [&](Int i, Int, bool) { removed.push_back(i); };
    f.game.initialized = true;
    city.buildings.entries[0] = {static_cast<std::int16_t>(site), 3, false};
    DistrictWork live{a, site};
    districts.districts = {&live};
    city.districts.ids = {0x10000};
    f.world.effects.destroy_district = [&](auto& dying, Int plot) {
        check(dying.archive.variables.back().name == "m_kReligion", "districts unregistered before callback");
        removed.push_back(plot);
    };
    {
        auto copy = city.buildings;
        check(copy.HasBuilding(0) && !copy.archive_owner, "copied buildings are detached from the archive");
    }
    check(removed.empty(), "snapshot destruction leaves the city alone");
    {
        GameCore::City::Instance unbound{{0, 0x30006}, f.grants.State(0).religion,
                                         FoundCity::CityConstruction{.world = &f.cities}};
        unbound.queue.effects.districts = &districts;
        unbound.queue.effects.buildings = &production;
        unbound.districts.ids = {0x10000};
        unbound.buildings.entries = city.buildings.entries;
        unbound.buildings.parent = nullptr;
        unbound.districts.parent = nullptr;
    }
    check(removed.empty() && !live.marked_for_delete, "null parents suppress both live callbacks");
    std::optional<BuildingEntry> transfer;
    transfer.emplace(city, f.world.GreatWorks(city));
    f.cities.players.at(0).Remove(city.GetID());
    transfer.reset();
    check(removed == std::vector<Int>{0, site} && live.marked_for_delete && districts.districts.empty(),
          "archive releases buildings before remaining districts");

    removed.clear();
    std::optional<BuildingCompletion> raw_completion;
    DistrictWork external{b, site + 1};
    districts.districts = {&external};
    {
        GameCore::City::Instance raw{{0, 0x30008}, f.grants.State(0).religion,
                                     FoundCity::CityConstruction{.world = &f.cities}};
        raw_completion.emplace(raw.buildings, 1).work = &work;
        definitions[0].completion = &*raw_completion;
        raw.queue.effects.buildings = &production;
        raw.buildings.entries = {{static_cast<std::int16_t>(site)}};
        raw.queue.effects.districts = &districts;
        raw.districts.ids = {0x10001};
        work.removing = [&](Int i, Int, bool) {
            check(raw.archive.variables.back().name == "m_kCitizens" && !external.marked_for_delete,
                  "scope exit unregisters buildings while districts remain live");
            removed.push_back(i);
        };
    }
    check(removed == std::vector<Int>{0, site + 1} && external.marked_for_delete,
          "stack city releases both live components once");

    removed.clear();
    DistrictWork snapshot{a, site};
    districts.districts = {&snapshot};
    {
        GameCore::City::Placement saved{f.grants, f.religions};
        auto& stored = *saved.players[0].Add(0, f.grants.State(0).religion, {.world = &saved});
        stored.queue.effects.buildings = &production;
        stored.buildings.entries = {{static_cast<std::int16_t>(site)}};
        stored.queue.effects.districts = &districts;
        stored.districts.ids = {0x10002};
        work.removing = [&](Int i, Int, bool) { removed.push_back(i); };
    }
    check(removed.empty() && !snapshot.marked_for_delete && districts.districts.size() == 1,
          "placement teardown leaves external snapshot services untouched");

    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World terrain{builder};
    DistrictConstruction::World sites{terrain, types};
    std::optional<DistrictConstruction::Construction> binding;
    DistrictWork west{a, site}, east{b, site + 1};
    check(player.AddAt(0x50003, west) == &west && player.AddAt(0x50001, east) == &east,
          "live district slots");
    districts.districts = {&east, &west};
    terrain.report_destroy = [&](auto& subject, DistrictWork& district) {
        check(subject.archive.variables.back().name == "m_kReligion" && district.marked_for_delete &&
              subject.districts.ids.back() == district.GetID(), "report before unlinking the last live ID");
        removed.push_back(district.plot);
    };
    {
        GameCore::City::Instance linked{{0, 0x30009}, f.grants.State(0).religion,
                                        FoundCity::CityConstruction{.world = &f.cities}};
        binding.emplace(sites, linked).Bind(districts);
        linked.districts.ids = {west.GetID(), UINT32_MAX, east.GetID()};
    }
    check(removed == std::vector<Int>{site + 1, site} && player.GetList().empty() &&
          districts.districts.empty() && !f.gameplay.calls,
          "linked destruction uses reverse city ID order, skips holes and releases player slots without RNG");
}

void coastal_cleanup() {
    Fixture f;
    auto& w = f.world;
    auto& city = f.create();
    const auto index = f.map.GetPlotIndex(center);
    auto& tile = f.cities.plots[index];
    auto& water = f.cities.plots[index + 1];
    water.water = true;
    water.landmass = 1;
    f.cities.landmass_sizes[1] = 10;
    water.improvement = 2;
    water.improvement_owner = 0;
    tile.improvement = 3;
    tile.improvement_owner = 2;
    PlotYield::DistrictState d{0, true};
    Int a = 0, b = 0;
    TurnDistrict combat_state{79, a, b};
    DistrictWork center_work{d, index, 0, &combat_state};
    GameCore::Player::Districts player{};
    GameCore::City::Districts districts{player, f.plots, {&center_work}};
    city.queue.effects.districts = &districts;
    w.world_builder = true;
    std::array<Governors::Site, 1> governor_sites{{{city.key.id, city.identity}}};
    Governors::Rules governor_rules;
    auto& player_view = *std::ranges::find(w.loyalty, 0, &GameCore::Player::CulturalIdentity::id);
    GameCore::Player::Governors governors{player_view, w.pressure, governor_rules, governor_sites};
    auto& assigned = governors.instances[1];
    assigned.assigned = city.key;
    governors.sync();
    w.city_rules[0].governors = &governors;
    std::string order;
    w.effects.signal = [&](Step step, GameCore::City::Instance& c, Int) {
        check(c.IsDelayedDeath() && w.state(c).destroying && !w.state(c).IsTransferring(),
              "flags visible before destruction signal");
        if (step == Step::destroying) order += 'D';
        if (step == Step::displace_spies) order += 'S';
        if (step == Step::remove_parks) order += 'P';
    };
    w.effects.release_name = [&](const std::string& name) {
        check(name == "Harbor", "builder releases name");
        order += 'N';
    };
    w.effects.displace = [&](GameCore::Player::ComponentID id, PlotCoord coord) {
        if (id == ComponentID{PlayerTypes(0), 79, ComponentID::DISTRICT} && coord == center) order += 'C';
        else if (id == ComponentID{PlayerTypes(0), Hash(index + 1), ComponentID::IMPROVEMENT}) order += 'I';
        else check(false, "unexpected displaced object");
    };
    w.Destroy(&city, false);
    check(assigned.assigned == Governors::unassigned && player_view.governors.front().assigned == nullptr,
          "bound governor manager releases the assignment before city destruction");
    governors.cities = {};
    check(order == "DSNCIP" && !tile.HasCityAttributes() && tile.valid_domains == 0 &&
          water.improvement == -1 && tile.improvement == -1, "coast does not allocate attributes after clear");
    auto& other = f.create();
    f.cities.owner_signal = [&](PlotCoord pos, auto current, auto) {
        if (pos == center && !current) f.cities.EditCityAttributes(*f.map.GetPlot(pos));
    };
    w.Remove(other);
    check(tile.HasCityAttributes() && tile.valid_domains && !(tile.valid_domains & 1),
          "coastal domain recomputation only for surviving attributes");
}

void naval_displacement() {
    Fixture f;
    auto& c = f.create();
    auto& w = f.world;
    auto& grants = f.grants;
    auto& owner = grants.State(0);
    grants.types.resize(2);
    grants.types[0].domain = 0;
    auto add = [&](Hash id, Int type) -> GameCore::Unit::Instance& {
        auto& unit = owner.units.try_emplace(id, GameCore::Unit::Instance{0, type, id}).first->second;
        unit.operations.location = center;
        unit.layer = 0;
        owner.movement.units[id].domain = grants.types[type].domain;
        grants.occupants.AddUnit({PlayerTypes(0), id, ComponentID::UNIT}, center, 0, f.map);
        ++grants.layer_zero_counts[f.map.GetPlotIndex(center)];
        return unit;
    };
    auto& first_ship = add(1, 0);
    auto& second_ship = add(2, 0);
    auto& land = add(3, 1);
    auto& dying = add(4, 0);
    dying.operations.delayed_death = true;
    const auto* sea = f.map.GetAdjacentPlot(center, 3);
    f.cities.plots.at(sea->index).water = true;
    grants.plot = [&](const auto&, const GameCore::Map::IInstance::Plot& p) {
        init::PlacementPlot plot;
        plot.water = sea == &p;
        return plot;
    };
    w.effects.friendly_count = [](const auto&, std::span<const GameCore::Player::ComponentID> occupants) {
        return Hash(occupants.size());
    };
    auto location = init::invalid;
    w.CheckSeaDestination(first_ship, *f.map.GetPlot(center), location);
    check(!location.IsValid(), "land skipped");
    w.CheckSeaDestination(first_ship, *sea, location);
    check(location == sea->location, "empty water");
    SetOwnerBeforeOccupation(c, 1);
    Destroy{w}.Start(c, {4, 3});
    check(first_ship.operations.location == sea->location && second_ship.operations.IsDelayedDeath() &&
          land.operations.location == center && !land.operations.IsDelayedDeath() &&
          dying.operations.location == center && !w.Find({0, first}), "naval displacement after raze");
}

struct Blockers : NotificationEffects {
    std::vector<std::pair<Int, Int>> changes;
    void Added(Int, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(Int, const GameCore::Reporting::Notification::Instance&, bool) override {}
    void Dismissed(Int, const GameCore::Reporting::Notification::Instance&) override {}
    void LocalBlockingChanged(Int before, Int after) override { changes.emplace_back(before, after); }
};

// Project the two action/city-*.jsonl before rows and selected setup fields,
// then exercise the actual message delivery and notification paths.
void archived_dispositions() {
    namespace req = CityCommandRequests;
    constexpr Hash keep = 0x029a5a40, raze = 0x880500fc;
    constexpr Int consider = Int(0xf510ddc3u), research = Int(0xeef11bf9u);
    const ComponentID target{PlayerTypes(0), 131073, ComponentID::CITY};
    for (Hash choice : {keep, raze}) {
        Fixture f;
        f.create(0, {12, 8}, true);
        f.create(1, {28, 16}, true);
        auto& c = f.create(0, {29, 0});
        auto& w = f.world;
        c.identity.original_owner = 1;
        SetOwnerBeforeOccupation(c, 1);
        SetLastTransferType(c, CityTransfer::combat);
        w.state(c).activation.SetJustConqueredFrom(1);
        f.turns.players[0].active = f.turns.players[0].human = f.turns.players[1].valid = true;
        f.turns.local_player = 0;
        GameCore::Player::Diplomacy relations;
        relations.at_war[1] = true;
        w.diplomacy[0].relations = &relations;
        f.gameplay.seed = 3853515706u;
        f.gameplay.calls = 609;
        f.gameplay.sync = 1;
        f.gameplay.resets = 0;
        check(c.key == WorkerCityID{int(target.GetOwner()), target.GetID()} && target.GetBits() == 0x0002000100020000 &&
              !w.IsOccupied(c, true) && w.CanRaze(c), "archived noncapital target");

        GameCore::XP2::Reporting::Notification::Manager notifications;
        notifications.Initialize(nullptr);
        Blockers effects;
        PlayerDecisions decisions{0, 0, true, true, true};
        decisions.more_to_research = true;
        std::vector<CityDecision> states;
        const auto refresh = [&] {
            states.clear();
            for (Int id : f.game.players[0].city_order) {
                auto* city = w.FindCity(0, Hash(id));
                states.push_back({Hash(id), false, false, city->GetJustConqueredFrom()});
            }
            decisions.cities = states;
        };
        refresh();
        GameCore::Reporting::Notification::Instance raze_notice, tech;
        raze_notice.InitializeDecision(DecisionType::ConsiderRazeCity, decisions);
        tech.InitializeDecision(DecisionType::ChooseTech, decisions);
        raze_notice.severity = 2;
        tech.severity = 1;
        check(raze_notice.type == 0xdac0133b && !raze_notice.can_user_dismiss &&
              raze_notice.check_expiry_on_add && raze_notice.blocking == consider &&
              !raze_notice.IsExpired(decisions) && raze_notice.IsValidForPhase(decisions),
              "consider raze depends on any newly conquered city");
        decisions.tactical_commands = false;
        check(!raze_notice.IsValidForPhase(decisions), "tactical phase for the blocker");
        decisions.tactical_commands = true;
        notifications.players[0].records = {tech, raze_notice};
        auto& blocker = f.turns.players[0].blocking_state;
        blocker = notifications.GetEndTurnBlocking(decisions);
        check(blocker == consider, "pending capture precedes research");
        std::string order;
        w.effects.update_blocking = [&](Int owner) {
            check(owner == 0, "retained blocker owner");
            refresh();
            notifications.UpdateEndTurnBlockingState(blocker, false, decisions, {.local_player = 0}, effects);
            order += 'B';
        };
        req::World live{w};
        live.context = [&](GameCore::City::Instance& actor) {
            CityCommandContext context{w, actor};
            context.report_command = [&](WorkerCityID city, WorkerCityID, Hash command, Int value) {
                const auto& activation = *w.FindCity(0, target.GetID());
                check(city.id == target.GetID() && command == CityCommand::destroy && !value &&
                      activation.GetJustConqueredFrom() == -1 && activation.GetJustRebelledFrom() == -1,
                      "both markers cleared before BaseHandler");
                order += 'C';
            };
            return context;
        };
        w.effects.signal = [&](Step step, GameCore::City::Instance& city, Int value) {
            if (step == Step::occupied || step == Step::razed) {
                check(value == 1 && w.Find(city.key) == &city &&
                      (step == Step::occupied ? w.IsOccupied(city, true) :
                         w.diplomacy[0].GetNumCitiesRazed(value) == 1), "signal observes live city and writes");
                order += step == Step::occupied ? 'K' : 'R';
            }
            if (step == Step::destroying) order += 'D';
            if (step == Step::displace_spies) order += 'S';
            if (step == Step::remove_parks) order += 'P';
        };
        GameCore::Messages::CityCommand message;
        req::Cache cache{live, {f.grants}, [](Int id) { return id == 0; },
            [&](const GameCore::Messages::CityCommand& broadcast) { message.Init(broadcast.target, broadcast.request); }};
        req::Arguments arguments{{req::Key::directive, choice}};
        check(cache.CanStartCommand(target, CityCommand::destroy, arguments), "native CanStart true");
        cache.RequestCommand(target, CityCommand::destroy, arguments);
        std::stringstream wire;
        MessageStream::Write(wire, GameCore::Messages::CityCommand::type);
        message.PutInBufferBody(wire);
        Hash digest = 2166136261u;
        for (unsigned char byte : wire.str()) digest = (digest ^ byte) * 16777619u;
        check(wire.str().size() == 32 && digest == (choice == keep ? 0xb53dff51 : 0x16e7568a),
              "archived disposition command fingerprint");
        Hash type;
        MessageStream::Read(wire, type);
        GameCore::Messages::CityCommand received;
        received.SetFromBufferBody(wire, live.handlers);
        w.paused = true;
        received.Execute(live);
        check(order.empty() && w.state(c).activation.GetJustConqueredFrom() == 1 && blocker == consider,
              "paused delivery leaves the choice pending");
        w.paused = false;
        received.Execute(live);
        auto* after = w.Find({0, target.GetID()});
        if (choice == keep) {
            check(order == "CKBB" && after == &c && w.IsOccupied(*after, true) &&
                  w.state(*after).activation.GetJustConqueredFrom() == -1 &&
                  w.state(*after).activation.GetJustRebelledFrom() == -1, "archived Keep after row");
        } else {
            check(order == "CRDSPBB" && !after && !w.pressure.at({29, 0}), "archived Raze absence");
            received.Execute(live);
            check(order == "CRDSPBB", "stale message has no effects");
        }
        check(raze_notice.IsExpired(decisions) && blocker == research &&
              effects.changes == std::vector<std::pair<Int, Int>>{{consider, research}},
              "one Consider Raze to Research transition during two updates");
        check(f.gameplay.seed == 3853515706u && f.gameplay.calls == 609 && !f.gameplay.resets &&
              f.gameplay.sync == 1 && !f.gameplay.locks, "recorded gameplay RNG endpoints");
    }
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
    city.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(129), false}};
    city.identity.occupied = true;
    SetOwnerBeforeOccupation(city, 3);
    f.world.diplomacy[0].occupying[3] = true;
    f.world.effects.free_city = [&](const GameCore::City::Instance& old) {
        check(&old == &city && f.game.players[0].city_order.size() == 1, "pre-transfer NPC snapshot");
        return FreeCityTransfer{old.key.owner, old.identity.location, 11};
    };
    Components::Context context;
    Components::Game registry(context, {});
    registry.AddComponent(std::make_unique<GameCore::FreeCities::Manager>(&f.npc), "FreeCitiesManager");
    registry.free_cities_index = 0;
    f.game.components = &registry;
    const auto* manager = GameCore::FreeCities::Manager::Get(registry);
    f.source.TransferCityByCulturalIdentity(first, free_id);
    auto& free = f.only(free_id);
    check(f.steps.front() == Step::losing && f.steps[1] == Step::transferring &&
          f.steps.back() == Step::rebelled && !f.world.diplomacy[0].occupying[3],
          "signals and former occupation recheck");
    check(manager && f.free.cities.empty() && manager->cities.size() == 1 && manager->cities[0].alive &&
          manager->cities[0].parent == &f.npc && manager->cities[0].urban_defenses == 11 && !free.identity.capital &&
          free.identity.accumulated[0].xIdentityTotal.raw == 129, "NPC creation and pending influence");
    check(f.world.FindCity(free_id, first)->GetJustRebelledFrom() == 0 && f.updates.empty(),
          "inactive AI cannot resolve decision");
    check(f.notices == std::vector<Notice>{{0, 0xf44f1408, 0}, {2, 0x01084acd, free_id}},
          "loss and revealed third party notices");
    f.turns.players[1].human = true;
    f.notices.clear();
    CityTransfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
    check(!manager->cities[0].alive && f.world.FindCity(1, first)->GetJustRebelledFrom() == free_id &&
          f.notices == std::vector<Notice>{{free_id, 0xf44f1408, free_id},
              {1, 0x291bf084, 1}, {2, 0x01084acd, 1}}, "human choice and free city retirement");
    check(f.gameplay.calls == 0 && f.map_random.calls == 0, "no implicit RNG");
}

void ai_decisions() {
    for (bool allied : {false, true}) {
        Fixture f;
        auto& city = f.create(free_id);
        city.identity.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(418), false}};
        GameCore::Player::Diplomacy relations;
        relations.allied[free_id] = allied;
        f.world.diplomacy[1].relations = &relations;
        f.turns.players[1].active = true;
        CityTransfer::Player{f.world, free_id}.TransferCityByCulturalIdentity(first, 1);
        const Int owner = allied ? free_id : 1;
        auto& result = f.only(owner);
        check(f.updates == std::vector<Int>{1} && f.world.state(result).activation.just_rebelled_from == -1,
              "active AI resolves decision and updates blocker");
        check(allied ? result.identity.HasBeenRejectedByPlayer(1) : result.identity.accumulated.empty(),
              "AI command dispatch");
        check(f.notices.back() == Notice{2, 0x01084acd, owner}, "re-fetch by location after command");
    }
}

void player_city_list() {
    Fixture f;
    auto& instance = f.game.players.at(0);
    Roster roster{f.source};
    auto& manager = *instance.EditCities();
    const auto& cities = *instance.GetCities();
    auto& live = manager.cities.Native();
    const auto& view = cities.cities.Native();
    check(live.begin() == live.end() && view.begin() == view.end() && view.GetList().empty(),
          "native city ranges start empty");
    check(&cities.GetPlayer() == &instance && &cities.GetList() == &manager.cities &&
          manager.Begin() == manager.End() && cities.Begin() == cities.End() &&
          !cities.GetPeakCities() && !cities.GetNumOriginalCapitalsCaptured(), "empty owner city list");

    auto& old = f.create();
    auto& other = f.create(0, {21, 7});
    auto& third = f.create(0, {32, 10});
    f.world.Destroy(&old);
    check(cities.GetPeakCities() == 3 && cities.GetList().size() == 2 &&
          &cities.Begin()->second == &other, "destroyed city leaves peak and advances first occupied slot");
    auto& replacement = f.create();
    check(replacement.key.id > third.key.id && &manager.Begin()->second == &replacement &&
          std::prev(manager.End())->first == third.key.id &&
          std::ranges::equal(roster.CityOrder(), std::array{replacement.key.id, other.key.id, third.key.id}),
          "new serial reuses first slot in activation order");
    check(&*live.begin() == &replacement && &*view.begin() == &replacement &&
          &*view.GetList().begin() == &replacement, "one mutable and const city identity");
    std::vector<Hash> order;
    for (const auto& city : view) order.push_back(city.GetID());
    check(order == std::vector<Hash>{replacement.GetID(), other.GetID(), third.GetID()},
          "city links follow slots after reuse");
    (*live.begin()).original_capital = true;
    other.identity.original_owner = 2;
    check(cities.Begin()->second.original_capital && !cities.GetNumOriginalCapitalsCaptured(),
          "exclude own original capital and foreign ordinary city");
    other.original_capital = true;
    replacement.identity.original_owner = 1;
    check(cities.GetNumOriginalCapitalsCaptured() == 2 && std::distance(cities.Begin(), cities.End()) == 3,
          "foreign original capitals counted regardless of current capital");
    check(!cities.HasCitiesFreshWaterHousingBonus(), "no city housing bonus by default");
    manager.SetCitiesFreshWaterHousingBonus(true);
    check(cities.HasCitiesFreshWaterHousingBonus(), "fresh water flag reaches owner view");
    manager.SetCitiesFreshWaterHousingBonus(false);
    manager.SetHomeContinent(4);
    manager.ChangeExtraStartingPopulationOffHomeContinent(INT32_MAX);
    manager.ChangeExtraStartingPopulationOffHomeContinent(0);
    check(cities.GetExtraStartingPopulationOffHomeContinent() == INT32_MAX && cities.home_continent == 4,
          "home selection and zero change");
    manager.ChangeExtraStartingPopulationOffHomeContinent(1);
    manager.SetHomeContinent(-1);
    check(cities.GetExtraStartingPopulationOffHomeContinent() == INT32_MIN && cities.home_continent == -1 &&
          !cities.HasCitiesFreshWaterHousingBonus() && !f.gameplay.calls, "signed city modifier wrap");
}

void player_unit_list() {
    Fixture f;
    Roster roster{f.source};
    auto& instance = f.game.players.at(0);
    auto& manager = *instance.EditUnits();
    const auto& units = *instance.GetUnits();
    std::vector<Hash> ids{8, 9};
    auto& live = manager.units.Native();
    const auto& view = units.units.Native();
    check(live.begin() == live.end() && view.begin() == view.end() && view.GetList().empty(),
          "native unit ranges start empty");
    check(&units.GetList() == &manager.units && !units.GetCount() &&
          manager.Begin() == manager.End() && units.Begin() == units.End() &&
          !units.GetUnitIDs(ids) && ids.empty(), "empty unit query clears caller output");
    constexpr Hash a = 0x70000, b = 0x20007, c = 0x10008;
    for (auto id : {b, c, a})
        manager.units.emplace(id, GameCore::Unit::Instance{0, id == b ? 7 : 9, id});
    manager.peak_units = 5;
    (*live.begin()).operations.delayed_death = true;
    check(&*view.begin() == &manager.units.at(a) && &*view.GetList().begin() == view.Find(0) &&
          view.Find(0x90007) == &manager.units.at(b) && !view.Find(UINT32_MAX),
          "native lookup ignores stale generations except for the invalid ID");
    check(units.GetCount() == 3 && units.GetPeakUnits() == 5 &&
          units.Begin()->second.operations.delayed_death && std::prev(manager.End())->first == c &&
          std::distance(units.Begin(), units.End()) == 3, "live unit iterators and historical peak");
    check(units.GetNumUnitsOfType(9) == 2 && units.GetNumUnitsOfType(7) == 1 &&
          !units.GetNumUnitsOfType(-1) && units.GetUnitIDs(ids) == 3 &&
          ids == std::vector<Hash>{a, b, c} && std::ranges::equal(roster.UnitOrder(), ids),
          "all slots including pending death, no type replacement or rank weighting");
    manager.units.erase(b);
    std::vector<Hash> order;
    for (const auto& unit : view) order.push_back(unit.GetID());
    check(order == std::vector<Hash>{a, c}, "native range retains delayed deaths and skips released slots");
    check(units.GetUnitIDs(ids) == 2 && ids == std::vector<Hash>{a, c} &&
          units.GetPeakUnits() == 5 && !f.gameplay.calls, "unit output replaced after deletion");
}

void city_list_teardown() {
    Fixture f;
    std::vector<Hash> retired;
    {
        GameCore::Player::Cities manager;
        for (Hash id : {0x10009, 0x20001}) {
            auto* city = manager.EditList().AddAt(id, WorkerCityID{0, id}, f.grants.State(0).religion);
            city->subscriptions[2] = [&, id] { retired.push_back(id); };
        }
    }
    check(retired == std::vector<Hash>{0x20001, 0x10009}, "city manager releases each live subscription in slot order");
}

void player_unit_placement() {
    Fixture f;
    f.grants.types.resize(1);
    f.grants.types[0].hash = 712;
    f.grants.types[0].base_moves = 2;
    f.grants.types[0].combat = 20;
    Roster roster{f.source};
    auto& owner = roster.grants;
    auto& units = owner.units.Native();
    GameCore::Unit::InitializationParameters initUnit;
    check(int(initUnit.m_eTemplate) == -1 && initUnit.m_eUnitTypeHash == UINT32_MAX &&
          initUnit.m_uiID == UINT32_MAX && initUnit.m_uiFormationID == UINT32_MAX &&
          !initUnit.m_CityID.IsValid() && !initUnit.m_bDoNotName && !initUnit.m_StartsLevied,
          "default parameters leave IDs and definition unset");
    GameCore::Unit::Placement::Parameters placement{center, GameCore::DirectionTypes{4}};
    std::vector<Hash> deaths;
    f.cities.dispatch = [&](FoundCity::Step step, auto*, GameCore::Unit::Instance* unit, Int) {
        if (step == FoundCity::Step::delayed_death) deaths.push_back(unit->GetID());
    };
    check(!units.Create(initUnit, placement) && units.GetList().empty() && deaths.empty(),
          "unknown unit skips placement and destruction");
    initUnit.m_eUnitTypeHash = 712;
    initUnit.m_CityID = GameCore::Player::CityID(GameCore::PlayerTypes{0}, 42);
    initUnit.m_StartsLevied = true;
    std::vector<Int> origins;
    f.grants.dispatch = [&](init::GrantStep step, Int, GameCore::Unit::Instance* unit, Int value) {
        if (step == init::GrantStep::game_unit && unit) {
            check(!unit->GetLocation().IsValid(), "placement follows creation callbacks");
            origins.push_back(value);
        }
    };
    f.grants.plot = [](const auto&, const auto& plot) {
        return init::PlacementPlot{.impassable = plot.location == center, .revealed = true};
    };
    check(!units.Create(initUnit, placement) && deaths == std::vector<Hash>{first} &&
          units.GetList().empty() && owner.movement.units.empty() && owner.movement.formations.empty() &&
          f.grants.occupants.GetLayers().empty(), "rejected placement destroys the new unit and formation");
    placement.m_kWhere = {13, 8};
    auto* unit = units.Create(initUnit, placement);
    check(unit && unit->GetID() == 0x20000 && unit->levied && unit->GetLocation() == placement.m_kWhere &&
          unit == &*units.begin() && units.Find(first) == unit && origins == std::vector<Int>{42, 42},
          "successful placement recycles the failed slot and preserves the source city");
    initUnit.m_uiID = 0x70000;
    check(!units.Create(initUnit, placement) && units.Find(first) == unit && units.GetList().size() == 1 &&
          deaths.size() == 1 && !f.gameplay.calls && !f.map_random.calls,
          "duplicate slot leaves the live unit and both RNG streams alone");
}

void player_unit_modifiers() {
    Fixture f;
    Roster roster{f.source};
    auto& manager = *f.game.players.at(0).EditUnits();
    manager.SetSettlingDisabled(true);
    manager.ChangeEmbarkedMovementModifier(INT32_MIN);
    manager.ChangeEmbarkedMovementModifier(-1);
    manager.ChangeRockBandAlbumSalesModifier(3);
    manager.ChangeRockBandAlbumSalesModifier(-8);
    check(manager.IsSettlingDisabled() && manager.GetEmbarkedMovementModifier() == INT32_MAX &&
          manager.GetRockBandAlbumSalesModifier() == -5, "unit flags and independent wrapping counters");
    manager.ChangeUpgradeCostModifier(1);
    check(manager.GetUpgradeCostModifier() == 2, "one percent truncates to two Q8 units");
    manager.ChangeUpgradeCostModifier(-1);
    check(manager.GetUpgradeCostModifier() == -1, "negative one percent floors before accumulation");
    manager.extra_build_by_type = {1, INT32_MAX};
    manager.ChangeExtraBuildCharges(-1, 5);
    manager.ChangeExtraBuildCharges(2, 5);
    manager.ChangeExtraBuildCharges(1, 1);
    manager.ChangeExtraBuildCharges(0, 2);
    check(manager.extra_build_by_type == std::vector<Int>{3, 0}, "ignore invalid types and clamp after wrap");
    manager.ChangeExtraBuildCharges(0, -8);
    manager.wall_attack_by_class = {0, INT32_MAX};
    manager.ChangeEnableWallAttackWholeGamePromotionClass(1, 1);
    manager.ChangeEnableWallAttackWholeGamePromotionClass(0, -2);
    check(!manager.extra_build_by_type[0] && manager.wall_attack_by_class == std::vector<Int>{-2, INT32_MIN},
          "build charges clamp and promotion counters remain signed");
    PlayerUnitProduction production;
    production.build_disabled = std::vector<bool>(2);
    production.SetBuildDisabled(1, true);
    production.SetFavoredProductionYield(PurchaseYield::faith);
    production.ChangeFavoredProductionYieldModifier(25);
    production.ChangeFavoredProductionYieldModifier(-1);
    check(!production.IsBuildDisabled(0) && production.IsBuildDisabled(1) &&
          production.GetFavoredProductionYield() == PurchaseYield::faith &&
          production.GetFavoredProductionYieldModifier() == 61, "live training entry and Q8 modifier");
    production.SetBuildDisabled(1, false);
    production.SetFavoredProductionYield(PurchaseYield::none);
    check(!production.IsBuildDisabled(1) && production.GetFavoredProductionYield() == PurchaseYield::none &&
          !f.gameplay.calls, "clear production settings without RNG");
}

void player_district_list() {
    Fixture f;
    auto& instance = f.game.players.at(0);
    GameCore::Player::Districts manager{};
    instance.districts = &manager;
    Roster roster{f.source};
    const auto& districts = *instance.GetDistricts();
    check(&districts.GetPlayer() == &instance && &districts.GetList() == &manager.districts &&
          districts.Begin() == districts.End() && districts.GetCount() == 0, "empty owner district registry");
    PlotYield::DistrictState state_a{1}, state_b{2};
    DistrictWork a{state_a, 24}, b{state_b, 93};
    instance.EditDistricts()->districts = {{0x10008, &a}, {0x90002, &b}};
    auto it = districts.Begin();
    check(districts.GetCount() == 2 && (it++)->second == &b && (it++)->second == &a &&
          it == districts.End(), "district traversal crosses blocks in slot order");
    manager.districts.erase(0x90002);
    check(districts.GetCount() == 1 && districts.Begin()->second == &a &&
          districts.GetList().size() == 1 && !f.gameplay.calls, "district removal visible to borrowed views");
}

void district_modifiers() {
    Fixture f;
    auto& instance = f.game.players.at(0);
    ZoningDefinition defs[2]{};
    defs[1].technology = defs[1].civic = 3;
    GameCore::Player::Districts districts{defs, {}};
    instance.districts = &districts;
    Roster roster{f.source};
    check(instance.GetID() == -1 && instance.GetTechs() == &roster.grants.techs &&
          instance.EditTechs() == &roster.grants.techs && instance.GetCulture() == &roster.grants.culture &&
          instance.EditCulture() == &roster.grants.culture && !f.gameplay.calls,
          "attached roster supplies research before the player ID is initialized");
    instance.id = 0;
    districts.SetDistrictUnlockTech(GameCore::DistrictTypes(0), GameCore::TechTypes(2));
    districts.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(0));
    districts.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(1));
    districts.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(2));
    districts.SetDistrictUnlockCivic(GameCore::DistrictTypes(0), GameCore::CivicTypes(2));
    districts.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(0));
    districts.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(1));
    districts.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(1));
    districts.owner = &instance;
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2}});
    Simulation::Test::SetResearchNodes(f.culture, {{0}, {1}, {2}});
    roster.grants.techs.acquired = {false, true, false};
    roster.grants.culture.acquired = {false, true, false};
    check(districts.HasDistrictUnlockModifiedTech(GameCore::DistrictTypes(1)) &&
          districts.HasDistrictUnlockModifiedCivic(GameCore::DistrictTypes(1)) &&
          !districts.HasDistrictUnlockModifiedTech(GameCore::DistrictTypes(3)) &&
          !districts.HasDistrictUnlockModifiedCivic(GameCore::DistrictTypes(3)) &&
          districts.UnlockTechs().size() == 4 && districts.UnlockCivics().size() == 4,
          "alternate unlocks read the attached owner's live research");
    check(!districts.HasDistrictUnlockModifiedTech(GameCore::DistrictTypes(0)) &&
          !districts.HasDistrictUnlockModifiedCivic(GameCore::DistrictTypes(0)) &&
          districts.UnlockCivics().size() == 4,
          "unowned overrides fail and duplicate rows remain stored");
    check(instance.GetID() == 0 && instance.GetTechs() == &roster.grants.techs &&
          instance.GetCulture() == &roster.grants.culture,
          "publishing the player ID preserves attached roster research");
    check(districts.HaveTechAndCivicToZone(1), "live alternate unlocks reach zoning");
    roster.grants.techs.acquired[1] = false;
    roster.grants.culture.acquired[1] = false;
    check(!districts.HaveTechToZone(1) && !districts.HaveCivicToZone(1), "eligibility follows owner graphs");

    f.grants.types.resize(2);
    f.grants.types[0].hash = 0xabcdef12;
    f.grants.types[1].hash = 0x54321098;
    districts.AddDistrictCreateUnit(GameCore::DistrictTypes(1), GameCore::UnitTypes(0));
    districts.AddDistrictCreateUnit(GameCore::DistrictTypes(0), GameCore::UnitTypes(0));
    districts.AddDistrictCreateUnit(GameCore::DistrictTypes(1), GameCore::UnitTypes(1));
    try {
        districts.AddDistrictCreateUnit(GameCore::DistrictTypes(0), GameCore::UnitTypes(2));
        check(false, "missing unit definition accepted");
    } catch (const std::out_of_range&) {
        check(districts.CreationUnits().size() == 3, "failed lookup does not append a default unit");
    }
    const auto& row = districts.CreationUnits().front();
    check(row.m_eUnitTypeHash == 0xabcdef12 && int(row.m_eDistrict) == 1 &&
          int(districts.CreationUnits()[1].m_eDistrict) == 0, "district key and resolved definition hash");
    std::swap(f.grants.types[0], f.grants.types[1]);
    check(districts.GetDistrictCreationUnit(GameCore::DistrictTypes(1)) == GameCore::UnitTypes(1),
          "resolve stored hash against current definition order");
    districts.RemoveDistrictCreateUnit(GameCore::DistrictTypes(2));
    districts.RemoveDistrictCreateUnit(GameCore::DistrictTypes(1));
    check(districts.CreationUnits().size() == 2 &&
          districts.GetDistrictCreationUnit(GameCore::DistrictTypes(1)) == GameCore::UnitTypes(0) &&
          districts.GetDistrictCreationUnit(GameCore::DistrictTypes(0)) == GameCore::UnitTypes(1),
          "remove just the first match");
    districts.RemoveDistrictCreateUnit(GameCore::DistrictTypes(1));
    check(districts.GetDistrictCreationUnit(GameCore::DistrictTypes(1)) == GameCore::UnitTypes(-1) &&
          !f.gameplay.calls, "no remaining creation grant");
}

void city_manager_lifecycle() {
    Fixture f;
    auto& instance = f.game.players.at(0);
    instance.id = 0;
    instance.ever_alive = true;
    instance.scratch = true;
    GameCore::Player::Districts districts{};
    instance.districts = &districts;
    auto& manager = f.cities.players[0];
    auto& rules = f.world.city_rules[0];
    PlayerBuildingProduction buildings;
    rules.buildings = &buildings;
    const BuildingDefinition defs[2]{};
    BuildingTraits traits;
    traits.civilization = std::span<const Int>{};
    rules.Clear(manager);
    check(!manager.FreeSize() && !manager.cities.Slots().Generation(), "clear without allocated blocks");
    manager.Add(0, f.grants.State(0).religion);
    manager.peak = 3;
    manager.continents = {1, 5};
    manager.SetHomeContinent(4);
    manager.ChangeExtraStartingPopulationOffHomeContinent(7);
    manager.SetCitiesFreshWaterHousingBonus(true);
    rules.banned_projects = buildings.banned = buildings.district_bans = districts.banned_districts = {1};
    rules.population_after_conquest = 20;
    buildings.urban_defenses = 9;
    manager.owner = &instance;
    rules.Reset(manager, defs, traits);
    check(manager.cities.empty() && manager.FreeSize() == 8 && manager.BeginFreeEntryIndex() == 0 &&
          manager.Capacity() == 8 && !manager.peak && !manager.cities.Slots().Generation() &&
          manager.continents.empty() && manager.home_continent == -1 && !manager.extra_off_continent &&
          !manager.fresh_water_housing && !rules.population_after_conquest && !buildings.urban_defenses &&
          rules.banned_projects.empty() && buildings.banned.empty() && buildings.district_bans.empty() &&
          districts.banned_districts.empty() && buildings.build_buildings == std::vector<Int>{0, 1},
          "reset preserves allocated blocks, rebuilds constructibility and clears modifiers");
    auto* row = manager.Add(0, f.grants.State(0).religion);
    check(row && row->GetID() == first, "first slot and serial after reset");
    rules.Clear(manager);
    check(manager.FreeSize() == 8 && !manager.cities.Slots().Generation() && manager.cities.empty(),
          "clear occupied blocks resets slots and serial");

    CityRules::LockHandler lock;
    const auto subscribe = [&](CityRules::LockHandler handler) {
        check(!rules.initialized && manager.cities.empty(), "subscribe after reset before initialized");
        lock = std::move(handler);
        return [&] {
            check(manager.cities.empty() && rules.initialized, "unsubscribe after reset");
            lock = {};
        };
    };
    rules.Initialize(instance, manager, defs, traits, subscribe);
    check(rules.initialized && rules.archive_id == 0x150000 && &manager.GetPlayer() == &instance && lock,
          "participant archive includes manager type for scratch player");
    auto* one = f.cities.Create(0, {});
    auto* two = f.cities.Create(0, {});
    for (auto* city : {one, two}) {
        city->yields.emplace(CityYields{city->city, city->citizens, city->queue, f.plots, city->plot_state});
        city->yields->cache.at(1) = 17;
    }
    rules.OnGameStateLocked(manager, false);
    check(one->yields->cache[1] && two->yields->cache[1], "unlock retains cached yields");
    lock(true);
    check(!one->yields->cache[1] && !two->yields->cache[1], "lock dispatched to every city");
    std::vector<Hash> visits;
    rules.Uninitialize(manager, defs, traits, [&](GameCore::City::Instance& city) {
        check(rules.archive_id == init::none && manager.cities.size() == 2, "archive invalid before callbacks");
        visits.push_back(city.GetID());
    });
    check(!rules.initialized && !lock && instance.city_order.empty() &&
          visits == std::vector<Hash>{first, 131073}, "ordered pre-clear signals then disconnection");
    instance.ever_alive = false;
    rules.Initialize(instance, manager, defs, traits, subscribe);
    check(rules.archive_id == init::none && rules.initialized, "nonparticipant still subscribes");
    rules.Uninitialize(manager, defs, traits);
}

void city_manager_bans() {
    Fixture f;
    auto& instance = f.game.players.at(0);
    instance.id = 0;
    ZoningDefinition defs[2]{};
    GameCore::Player::Districts districts{defs, {0, 0}};
    instance.districts = &districts;
    Roster roster{f.source};
    auto& manager = *instance.EditCities();
    auto& rules = f.world.city_rules.at(0);
    PlayerBuildingProduction buildings;
    rules.buildings = &buildings;
    Int reports = 0;
    rules.report = [&](Hash event, Int owner, Int value) {
        check(event == 0x93556d2d && owner == 0 && value == -3 && buildings.GetCityUrbanDefenses() == -3,
              "defenses committed before reporting");
        ++reports;
    };
    rules.SetCityUrbanDefenses(manager, -3);
    rules.SetCityUrbanDefenses(manager, -3);
    check(reports == 2, "identical defense writes still report");
    auto& first_city = *f.cities.Create(0, {});
    auto& second_city = *f.cities.Create(0, {});
    auto& a = first_city.queue;
    auto& b = second_city.queue;
    const GameCore::City::BuildQueueNode project{{ProductionKind::project, 1}}, district{{ProductionKind::district, 1}};
    a.entries = {project, district, project};
    b.entries = {district, project};
    a.projects_q8 = b.projects_q8 = {0, 512};
    std::vector<Int> orders;
    rules.report_order = [&](GameCore::City::BuildQueue& queue, Int kind, Int removed) {
        check(removed == -1, "queue removed item sentinel");
        orders.push_back((&queue == &a ? 10 : 20) + kind);
    };
    rules.SetProjectProductionBanned(manager, -1, true);
    rules.SetDistrictProductionBanned(manager, -1, true);
    check(rules.banned_projects.empty() && districts.banned_districts.empty(), "invalid bans ignored");
    rules.SetProjectProductionBanned(manager, 1, true);
    rules.SetProjectProductionBanned(manager, 1, true);
    rules.SetProjectProductionBanned(manager, 1, false);
    check(rules.IsProjectProductionBanned(1) && !rules.IsProjectProductionBanned(2) &&
          a.GetSize() == 1 && b.GetSize() == 2 && !a.projects_q8[1] && b.projects_q8[1] == 512 &&
          orders == std::vector<Int>{13, 13}, "project ban filters by front, removes all matching orders");
    rules.SetProjectProductionBanned(manager, 1, false);
    check(!rules.IsProjectProductionBanned(1), "project unban removes one copy");
    rules.SetDistrictProductionBanned(manager, 1, true);
    rules.SetDistrictProductionBanned(manager, 1, true);
    rules.SetDistrictProductionBanned(manager, 1, false);
    check(districts.IsCityProductionBanned(1) && a.IsEmpty() && b.GetSize() == 1 &&
          orders == std::vector<Int>{13, 13, 12, 22}, "district ban visits current queues in slot order");
    rules.SetDistrictProductionBanned(manager, 1, false);
    check(!districts.IsCityProductionBanned(1), "district unban removes one copy");

    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World terrain{builder};
    DistrictConstruction::World sites{terrain, defs};
    DistrictConstruction::Construction construction{sites, first_city};
    GameCore::City::Districts production{districts, f.plots, {}};
    construction.Bind(production);
    auto* placed = construction.Create(center, 1, false, false);
    check(placed, "district placement for removal");
    a.districts_q8 = {0, 650};
    a.zoning_plots = {-1, static_cast<std::int16_t>(placed->plot)};
    a.entries = {district, project, district};
    a.effects.delayed_death = true;
    check(!rules.JustRemoveDistrict(first_city, -1) && a.GetSize() == 3 &&
          rules.JustRemoveDistrict(first_city, 1) && a.GetSize() == 1 && a.pending_front &&
          !a.districts_q8[1] && a.zoning_plots[1] == -1 && production.districts.empty() &&
          sites.placed.empty() && orders.size() == 4, "remove incomplete site before orders, suppress reports");
    check(!rules.RemoveDistrict(first_city, 1) && a.pending_front, "no new front check on miss");
    a.entries = {district, project};
    check(rules.RemoveDistrict(first_city, 1) && !a.pending_front && !f.gameplay.calls,
          "remove triggers new front work after all matches");
}

void district_manager_lifecycle() {
    Fixture f;
    auto& player = f.game.players.at(2);
    player.id = 2;
    player.ever_alive = true;
    ZoningDefinition definitions[6]{};
    definitions[2].cost = 80;
    init::DistrictManager manager;
    manager.definitions = definitions;
    const Int civilization[]{4}, leader[]{8};
    const init::DistrictTraits::Row rows[]{
        {4, {2}, {-1}}, {8, {3}, {4}}, {9}, {}, {5}, {-1, {}, {8}}
    };
    init::DistrictTraits traits{civilization, leader, rows};
    manager.Initialize(player, traits, 2);
    check(player.GetDistricts() == &manager && manager.archive_id == 0x190002 &&
          &manager.GetPlayer() == &player && manager.GetCost(2) == 80 &&
          std::ranges::equal(manager.replacements, std::array{0, -1, 0, 1, -1, -1}, {}, [](auto type) { return int(type); }),
          "civilization and leader replacements run before exclusions and skip mapped bases");
    manager.SetCanEverZone({});
    check(!manager.CanEverZone(0) && manager.GetBuildDistrict(3) == -1, "missing definitions deny all");
    manager.SetCanEverZone({std::span<const Int>{}, {}, rows});
    check(manager.CanEverZone(3) && manager.CanEverZone(5) && !manager.CanEverZone(4),
          "present definition with empty trait list enables ordinary districts");
    manager.free_buildings = manager.non_specialty_envoys = 1;
    manager.free_building_exceptions[1] = manager.district_envoys[2] = 4;
    manager.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(1), GameCore::DistrictTypes(2), GameCore::UnitPromotionClassTypes(3));
    manager.StreamValue(manager.m_aCreationUnits).emplace_back();
    manager.AddDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1), 3, false, false,
        GameCore::ImprovementTypes(-1));
    manager.SetDistrictUnlockTech(GameCore::DistrictTypes(1), GameCore::TechTypes(3));
    manager.SetDistrictUnlockCivic(GameCore::DistrictTypes(2), GameCore::CivicTypes(1));
    manager.AddDistrictCannotBeBuiltAdjacentToCity(0);
    manager.AddFeatureRequiredForSpecialtyDistricts(1);
    manager.banned_districts.push_back(2);
    manager.Reset(traits, 4);
    check(!manager.free_buildings && !manager.non_specialty_envoys &&
          std::ranges::equal(manager.free_building_exceptions, std::vector<Int>(6)) && std::ranges::equal(manager.district_envoys, std::vector<Int>(6)) &&
          std::ranges::equal(manager.no_adjacent_city, std::vector<Int>(6)) && std::ranges::equal(manager.required_features, std::vector<Int>(4)) &&
          manager.AbilityGrants().empty() && manager.CreationUnits().empty() && manager.CreationYields().empty() &&
          manager.UnlockTechs().empty() && manager.UnlockCivics().empty() && manager.IsCityProductionBanned(2),
          "district reset retains separate city ban state");
    manager.SetDistrictUnlockCivic(GameCore::DistrictTypes(1), GameCore::CivicTypes(3));
    manager.AddDistrictCannotBeBuiltAdjacentToCity(2);
    manager.Uninitialize();
    check(manager.archive_id == init::none && manager.costs.empty() && manager.UnlockCivics().empty() &&
          manager.GetDistrictCannotBeBuiltAdjacentToCity(2) && manager.GetBuildDistrict(2) == 0,
          "uninitialization retains modifier counts and build table");
    player.ever_alive = false;
    manager.Initialize(player, traits, 0);
    check(manager.archive_id == init::none && manager.GetCost(2) == 80 && !f.gameplay.calls,
          "nonparticipant district reset");
}

void player_views() {
    Fixture f;
    const auto key = f.create(2).key.id;
    Player source{f.world, 2};
    auto& p = f.game.players[2];
    p.id = 2;
    p.era = 4;
    const auto& view = p;
    check(!view.GetCulturalIdentity() && !p.EditCulturalIdentity() && !view.GetCities() && !view.GetUnits() && !view.GetFormations() &&
          !view.GetDistricts() && !view.GetImprovements() && !p.EditTurnManager() &&
          !view.GetEras() && view.GetEra() == 4,
          "unbound player has no manager views");
    {
        Roster roster{source};
        auto& owner = roster.grants;
        check(view.GetCulturalIdentity() == &f.world.pressure.player(2) &&
              p.EditCulturalIdentity() == view.GetCulturalIdentity(), "live identity manager");
        std::erase(f.game.lists.alive, 2);
        f.world.RefreshViews();
        check(view.GetCulturalIdentity() == &f.world.inactive.front() &&
              p.EditCulturalIdentity() == view.GetCulturalIdentity() &&
              view.GetCulturalIdentity()->id == 2, "identity survives removal from the living roster");
        f.game.lists.alive = f.game.lists.ever_alive;
        f.world.RefreshViews();
        check(view.GetCulturalIdentity() == &f.world.loyalty.front(), "refreshed identity manager");
        check(p.EditTurnManager() == &roster.manager && view.GetCities() == &f.cities.players.at(2) &&
              p.EditCities() == view.GetCities() && view.GetCities()->cities.contains(key),
              "turn manager and owner city container");
        check(view.GetUnits() == &owner && p.EditUnits() == &f.grants.State(2) &&
              p.EditFormations() == &owner.movement.formations &&
              view.GetFormations() == p.EditFormations(), "unit and formation ownership");
        check(view.GetTechs() == &owner.techs && p.EditTechs() == &owner.techs &&
              view.GetCulture() == &owner.culture && p.EditCulture() == &owner.culture &&
              view.GetTreasury() == &owner.treasury && p.EditTreasury() == &owner.treasury &&
              view.GetReligion() == &owner.religion && p.EditReligion() == &owner.religion,
              "starting components are available before upkeep");
        check(!view.GetTrade() && !view.GetStats() && !view.GetResources() && !view.GetDiplomacy() &&
              !view.GetEspionage() && !view.GetInfluence() && !view.GetGreatPeoplePoints() &&
              !p.EditQuests() && !p.EditScoring(), "unattached optional components");
        GameCore::Player::Eras eras{f.ages, 2};
        p.EditTurnManager()->player_eras = &eras;
        check(view.GetEras() == &eras && p.EditEras() == &eras && view.GetEra() == 4,
              "era comes from the active era manager");
        p.EditEras()->Reset();
        check(p.era == -1 && view.GetEra() == -1, "era reset reaches player storage");
        GameCore::Player::Districts districts{};
        p.districts = &districts;
        check(view.GetDistricts() == &districts && p.EditDistricts() == &districts,
              "district production component");
        p.EditDistricts()->costs.push_back(83);
        check(view.GetDistricts()->GetCost(0) == 83, "district costs remain live");
        p.districts = nullptr;
        GameCore::ObjectPairing::Manager pairs;
        ImprovementCapture improvements{2, true, f.map, pairs};
        roster.manager.improvements = &improvements;
        check(view.GetImprovements() == &improvements && p.EditImprovements() == &improvements,
              "same improvements used for activation");

        GameCore::Player::Influence influence;
        GameCore::Player::Resources resources{Economic{100}, {}};
        PlayerUpkeep active{f.techs, owner.techs, owner.treasury, f.culture, owner.culture,
                            influence, resources};
        roster.manager.upkeep = &active;
        active.faith.emplace(owner.religion, f.religions, Simulation::Religion::FaithInputs{f.faith}, f);
        GameCore::Trade::Manager trade{f.map};
        active.trade.emplace(trade, 2);
        check(!view.GetTrade() && !p.EditTrade() && trade.players.empty(), "trade lookup never inserts");
        auto& routes = trade.players[2];
        GameCore::Congress::Manager congress;
        congress.players[0].favor = 43;
        auto& voter = congress.players[2];
        voter.favor = 12;
        GameCore::Player::Stats stats{owner.treasury, voter};
        owner.statistics = &stats;
        check(view.GetStats() == &stats && p.EditStats() == &stats, "training statistics fallback");
        owner.statistics = nullptr;
        active.stats = &stats;
        GameCore::Player::Diplomacy diplo;
        active.diplomacy = &diplo;
        GameCore::Player::Espionage spies{2};
        active.espionage = &spies;
        GameCore::Player::GreatPeoplePoints points{f.people, nullptr};
        active.great_people.emplace(points, PlotYield::YieldTypes{0,1,2,3,4,5});
        GameCore::Player::Quests quests;
        active.quests = &quests;
        Score::Player scores{.id = 2};
        GameCore::Player::Scoring scoring{scores};
        active.scoring = &scoring;

        check(view.GetTrade() == &routes && p.EditTrade() == &routes &&
              view.GetResources() == &resources && p.EditResources() == &resources &&
              view.GetInfluence() == &influence && p.EditInfluence() == &influence && &influence.EditPlayer() == &p,
              "trade, resources and influence borrow the active managers");
        check(view.GetStats() == &stats && p.EditStats() == &stats &&
              view.GetDiplomacy() == &diplo && p.EditDiplomacy() == &diplo &&
              view.GetEspionage() == &spies && p.EditEspionage() == &spies,
              "statistics, diplomacy and espionage identity");
        check(view.GetGreatPeoplePoints() == &points && p.EditGreatPeoplePoints() == &points &&
              p.EditQuests() == &quests && p.EditScoring() == &scoring, "points, quests and scoring");
        p.EditInfluence()->tokens_to_give = 3;
        p.EditDiplomacy()->met[5] = true;
        check(view.GetInfluence()->GetTokensToGive() == 3 && diplo.met[5] && view.GetFavor(congress) == 12,
              "live changes and favor selected by player ID");
        voter.favor = 9;
        check(view.GetFavor(congress) == 9 && f.gameplay.calls == 0, "favor changes are uncached");
        roster.manager.upkeep = nullptr;
        check(!p.EditTrade() && !p.EditStats() && !p.EditResources() && !p.EditDiplomacy() &&
              !p.EditEspionage() && !p.EditInfluence() && !p.EditGreatPeoplePoints(),
              "detaching upkeep leaves no stale pointers");
        p.game = &f.game;
        f.world.loyalty.front().ChangeAlwaysLoyalCoastalHomeContinentCount(4);
        check(p.Reset() && !p.GetCulturalIdentity()->AlwaysLoyalCoastalHomeContinentCount() && !f.gameplay.calls,
              "reset updates the bound loyalty manager");
        std::erase(f.game.lists.alive, 2);
        f.world.RefreshViews();
        f.world.inactive.front().ChangeAlwaysLoyalCoastalHomeContinentCount(2);
        check(f.game.InitializePlayerInstance(2, -1) && p.GetCulturalIdentity()->m_syncArchive.GetID() == 0x2b0002 &&
              !p.GetCulturalIdentity()->AlwaysLoyalCoastalHomeContinentCount(), "initialization rebinds an inactive identity");
        f.game.UninitializePlayerInstance(2);
        check(p.GetCulturalIdentity()->m_syncArchive.GetID() == UINT32_MAX && !f.gameplay.calls && !f.map_random.calls,
              "teardown unregisters identity even for an inactive player");
    }
    check(!p.GetCulturalIdentity() && !p.EditTurnManager() && !p.EditCities() && !p.EditUnits() &&
          !p.EditFormations() && !p.EditEras() && !p.EditImprovements(), "roster destruction unbinds the player");
}

void player_yields() {
    Fixture f;
    auto& p = f.game.players[0];
    p.id = 0;
    auto& defs = f.defs;
    Test::YieldEffectFixture args{"YIELD_FAITH", "YIELD_GOLD", "YIELD_CULTURE",
                                 "YIELD_PRODUCTION", "YIELD_SCIENCE", "YIELD_FOOD"};
    defs.types = {5, 3, 1, 4, 2, 0};
    const auto& types = defs.types;
    defs.yields = {{PlotYield::faith}, {PlotYield::gold}, {PlotYield::culture},
                   {PlotYield::production}, {PlotYield::science}, {PlotYield::food}, {0x9999}};
    check(PlotYield::FindYield(defs, 0) == &defs.yields[0] &&
          PlotYield::FindYield(defs, PlotYield::culture) == &defs.yields[2] &&
          !PlotYield::FindYield(defs, 0x1234) &&
          PlotYield::FindYieldIndex(defs, PlotYield::gold) == 1 &&
          PlotYield::FindYieldIndex(defs, 4) == 4 && PlotYield::FindYieldIndex(defs, init::none) == -1,
          "yield lookups by position and type");
    check(!p.GetYieldRate(0x1234, defs) && !p.GetYieldRate(PlotYield::food, defs) &&
          !p.GetYieldRate(3, defs) && !p.GetYieldRate(0x9999, defs), "unsupported yields need no source");
    p.ChangeYieldRate(GameCore::YieldTypes(types.food), 6);
    p.ChangeYieldRate(GameCore::YieldTypes(static_cast<Int>(PlotYield::gold)), 8);
    bool missing = false;
    try { (void)p.GetYieldRate(types.gold, defs); }
    catch (const std::logic_error&) { missing = true; }
    check(missing, "an unbound supported yield is explicit");

    Roster roster{f.source};
    auto& owner = roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep active{f.techs, owner.techs, owner.treasury, f.culture, owner.culture,
                        influence, resources};
    roster.manager.upkeep = &active;
    active.faith.emplace(owner.religion, f.religions, Simulation::Religion::FaithInputs{f.faith}, f);
    active.faith->inputs.tokens = 33;
    active.gold.beliefs_q8 = 65;
    active.culture_turn.yield.tokens_q8 = 129;
    active.science.tributaries_q8 = 257;
    std::vector<Int> reports;
    active.culture_turn.report = [&](Simulation::Civics::Report report, Int civic) {
        check(report == Simulation::Civics::Report::culture_changed && civic == -1, "culture report");
        reports.push_back(types.culture);
    };
    active.research_effects.report = [&](Research::Report report, Int tech) {
        check(report == Research::Report::science_changed && tech == -1, "science report");
        reports.push_back(types.science);
    };
    owner.treasury.gold_report = [&](Int id) {
        check(id == 0, "gold report");
        reports.push_back(types.gold);
    };
    check(p.GetYieldRate(PlotYield::culture, defs) == 129 && p.GetYieldRate(types.gold, defs) == 65 &&
          p.GetYieldRate(types.science, defs) == 257 && p.GetYieldRate(PlotYield::faith, defs) == 33,
          "component yields preserve fractions");
    p.ChangeYieldRate(GameCore::YieldTypes(types.culture), 2);
    p.ChangeYieldRate(GameCore::YieldTypes(types.gold), -1);
    p.ChangeYieldRate(GameCore::YieldTypes(types.science), 0x1000003);
    p.ChangeYieldRate(GameCore::YieldTypes(types.faith), 4);
    p.ChangeYieldRate(GameCore::YieldTypes(types.culture), 0);
    p.ChangeYieldRate(GameCore::YieldTypes(static_cast<Int>(PlotYield::gold)), 99);
    p.ChangeYieldRate(GameCore::YieldTypes(types.production), 99);
    check(owner.culture.GetCultureRateChange() == 512 && owner.treasury.GetGoldRateChange() == -256 &&
          owner.techs.GetScienceRateChange() == 768 && owner.religion.GetFaithRateChange() == 1024,
          "whole amounts wrap to signed Q8 and hashes do not mutate");
    check(reports == std::vector<Int>{2, 1, 4} && f.faith_reports == 1,
          "one report per changed rate in dispatch order");
    check(p.GetYieldRate(types.culture, defs) == 641 && p.GetYieldRate(PlotYield::gold, defs) == -191 &&
          p.GetYieldRate(PlotYield::science, defs) == 1025 && p.GetYieldRate(types.faith, defs) == 1057,
          "current rates reach all four dispatch paths");
    using GameEffects::Effects::AdjustPlayerYieldChange;
    auto bonus = args.Create<AdjustPlayerYieldChange>("YIELD_SCIENCE", "-1.25");
    reports.clear();
    check(bonus->Apply(&p) && p.GetYieldRate(types.science, defs) == 513 &&
          bonus->Remove(&p) && p.GetYieldRate(types.science, defs) == 1025,
          "player yield effect floors Q8 before changing the current science rate");
    for (auto name : {"YIELD_FOOD", "UNKNOWN"}) {
        auto ignored = args.Create<AdjustPlayerYieldChange>(name, "1");
        check(ignored->Apply(&p) && ignored->Remove(&p) &&
              reports == std::vector<Int>{types.science, types.science},
              "unsupported and missing player yields succeed without reports");
    }
    active.science.in_anarchy = true;
    check(!p.GetYieldRate(types.science, defs) && f.gameplay.calls == 0, "live queries without RNG");
}

void activation() {
    Fixture f;
    const auto first_id = f.create().key.id;
    const auto second_id = f.create(0, {21,7}).key.id;
    f.turns.players[1].human = true;
    Roster roster{f.source};
    auto& manager = roster.manager;
    auto& owner = roster.grants;
    auto standalone = GameCore::Player::TurnManager::Initialize(owner.movement, roster);
    standalone.Reset();
    standalone.Uninitialize();
    check(&standalone.player == &owner.movement && &standalone.effects == &roster &&
          &manager.Gameplay() == &f.gameplay, "turn manager retains initialization bindings");
    std::array<GameCore::Definition::Building_XP2,2> defs{};
    BorderExpansion border{f.map,f.gameplay};
    std::map<Hash, BuildingCompletion> completions;
    for (auto key : roster.CityOrder()) {
        auto* city = f.world.Find({0,key});
        completions.try_emplace(key, city->buildings, 0);
        city->turn.SetProjectProduction(true);
    }
    std::vector<Hash> visits;
    roster.city_inputs = [&](GameCore::City::Instance& city, ActivationCity&) {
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
    auto& unit = owner.units.emplace(first, GameCore::Unit::Instance{0, 0, first}).first->second;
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

void disposeCapturedCity() {
    using GameCore::AI::CityDisposition;
    using GameCore::AI::DiplomaticActions;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;

    Fixture f;
    f.defs.terrains = PlotRows::terrains({{100, false}, {101, true}});
    f.defs.features = PlotRows::features({{200, false}});
    f.plots.plots.resize(f.map.GetPlotCount());
    for (auto& tile : f.plots.plots) tile.terrain = 0;
    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World wonders{builder};
    GameCore::Map::Instance mapInstance{f.map, wonders};
    f.game.map_instance = &mapInstance;

    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto liberateRow = std::make_unique<def::DiplomaticAction>();
    liberateRow->SetCollectionIndex(0);
    liberateRow->SetDiplomaticActionType("DIPLOACTION_LIBERATE_CITY");
    const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions()).push_back(std::move(liberateRow));

    GameCore::Game::Instance active;
    active.global_ai = &context.global_ai;
    auto* savedGame = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
    context.global_ai.Initialize();
    context.global_ai.indices.diplomacy.DIPLOACTION_LIBERATE_CITY = DiplomaticActions{0};

    // Player 0 (major conqueror), player 1 (major enemy), player 2 (major ally/third), player 3 (minor city-state).
    f.config.slots[0].level = init::major;
    f.config.slots[1].level = init::major;
    f.config.slots[2].level = init::major;
    f.config.slots[3].level = Religion::minor_level;
    f.turns.players[3].major = false;
    for (Int id : {0, 1, 2, 3}) {
        f.turns.players[id].valid = true;
        f.game.player_to_index[id] = f.game.player_to_id[id] = id;
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
        f.game.players[id].ever_alive = true;
    }

    Roster roster0{f.source};
    auto& owner = f.game.players[0];
    owner.roster = &roster0;
    auto& ai = f.world.diplomacy.at(0);
    owner.m_pkDiplomaticAi = &ai;
    ai.Initialize(&owner);

    GameCore::Game::DiplomaticRelations relations(64);
    GameCore::Player::Diplomacy dip0, dip1, dip2, dip3;
    dip0.player = 0; dip1.player = 1; dip2.player = 2; dip3.player = 3;
    relations.players[0] = &dip0;
    relations.players[1] = &dip1;
    relations.players[2] = &dip2;
    relations.players[3] = &dip3;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Contact::Manager contacts{f.game, relations, sessions, 0};
    Simulation::Deals::Context dealContext;
    Simulation::Diplomacy::WarContext warContext{dealContext};
    Simulation::Diplomacy::ProposalEffects proposals{warContext};
    Simulation::Diplomacy::DiplomacyState dipState{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &dipState;

    // Captured city owned by player 0 at (12, 8), originally founded by 1, conquered from 1.
    auto& captured = f.create(0, {12, 8}, false);
    captured.identity.original_owner = 1;
    captured.identity.owner_before_occupation = 1;
    f.world.state(captured).activation.SetJustConqueredFrom(1);
    f.world.RefreshViews();
    const auto plotIndex = f.map.GetPlotIndex({12, 8});

    // Helper: set liberate preference (-1 = DISFAVORED, 0 = NEUTRAL, 1 = FAVORED).
    auto setLiberate = [&](int pref) {
        ai.EditDiplomaticPreferences().assign(1, pref);
    };

    // 1. Fewer than 3 cities -> KEEP (0) even though CanRaze is true and plot is inland.
    setLiberate(-1);
    check(f.world.CanRaze(captured, 0) &&
          ai.DisposeOfCapturedCity(&captured) == CityDisposition{0},
          "fewer than 3 cities keeps captured city");

    // Add 2 more cities for player 0 so GetCount() == 3.
    f.create(0, {2, 2}, true);
    f.create(0, {6, 2}, false);
    f.world.RefreshViews();

    // 2. CanRaze == false (original major capital) -> KEEP (0).
    captured.original_capital = true;
    check(!f.world.CanRaze(captured, 0) &&
          ai.DisposeOfCapturedCity(&captured) == CityDisposition{0},
          "unrazeable original major capital is kept");
    captured.original_capital = false;

    // 3. >= 3 cities, neutral loyalty (>= -10), inland & no fresh water -> RAZE (3).
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{3},
          "inland dry city with >= 3 cities is razed");

    // 4. Coastal land (neighbor ocean tile with landmass size >= 10) with >= -10 loyalty -> KEEP (0).
    const auto* neighbor = f.map.GetPlotFromDeltaWithRangeCheck({12, 8}, 1, 0, 1);
    check(neighbor != nullptr, "coastal test neighbor");
    f.cities.plots.at(neighbor->index).water = true;
    f.cities.plots.at(neighbor->index).landmass = 7;
    f.cities.landmass_sizes[7] = 12;
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{0},
          "coastal captured city with adequate loyalty is kept");

    // 5. Severe negative loyalty (< -10) -> RAZE (3) even if coastal!
    auto& enemyCity = f.create(1, {16, 8}, true);
    enemyCity.city.population = 30;
    f.world.RefreshViews();
    auto enemyIdentity = std::ranges::find_if(f.world.loyalty, [](const auto& p) { return p.id == 1; });
    check(enemyIdentity != f.world.loyalty.end(), "enemy player loyalty entry");
    enemyIdentity->governors.push_back({&enemyCity.identity, false, 0, GameCore::FixedPoint{15}.raw, 0, 0});
    check(GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
              f.world.pressure, 0, captured.GetLocation(), true) < GameCore::FixedPoint{-10}.raw &&
          ai.DisposeOfCapturedCity(&captured) == CityDisposition{3},
          "severe negative loyalty (< -10) razes even coastal city");

    // Reset foreign pressure; test fresh water (river) keeping an inland city.
    enemyIdentity->governors.clear();
    enemyCity.city.population = 1;
    f.cities.plots.at(neighbor->index).water = false;
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{3},
          "back to inland dry -> raze");
    mapInstance.GetTerrainBuilder().edges[plotIndex].river_count = 1;
    check(mapInstance.View(plotIndex).IsFreshWater() &&
          ai.DisposeOfCapturedCity(&captured) == CityDisposition{0},
          "fresh water plot keeps captured city");
    mapInstance.GetTerrainBuilder().edges[plotIndex].river_count = 0;

    // 6. Liberation rules.
    // Original owner 3 (minor), conquered from 1, owner before occupation 2.
    captured.identity.original_owner = 3;
    captured.identity.owner_before_occupation = 2;
    f.world.state(captured).activation.SetJustConqueredFrom(1);

    // DISFAVORED (-1) skips all liberation and keeps/razes (inland dry -> 3).
    setLiberate(-1);
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{3},
          "DISFAVORED LIBERATE_CITY never liberates");

    // NEUTRAL (0) liberates to minor original owner -> 2 (LIBERATE_FOUNDER).
    setLiberate(0);
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{2},
          "NEUTRAL LIBERATE_CITY liberates to minor founder");

    // Original owner 2 (major, NOT allied) + ownerBeforeOccupation 2 (NOT allied) -> falls through to raze (3).
    captured.identity.original_owner = 2;
    captured.identity.owner_before_occupation = 2;
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{3},
          "NEUTRAL LIBERATE_CITY does not liberate to unallied major");

    // FAVORED (+1) liberates to unallied major founder -> 2 (LIBERATE_FOUNDER).
    setLiberate(1);
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{2},
          "FAVORED LIBERATE_CITY liberates to unallied major founder");

    // FAVORED (+1) when originalOwner == justConqueredFrom, ownerBeforeOccupation != justConqueredFrom -> 1 (LIBERATE_PREVIOUS).
    captured.identity.original_owner = 1;
    captured.identity.owner_before_occupation = 2;
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{1},
          "FAVORED LIBERATE_CITY liberates to previous owner before occupation");

    // NEUTRAL (0) + allied with previous owner 2 -> 1 (LIBERATE_PREVIOUS).
    setLiberate(0);
    relations.SetIsAllied(0, 2, 0, 1);
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{1},
          "NEUTRAL LIBERATE_CITY liberates to allied previous owner");

    // NEUTRAL (0) + original owner 2 (allied major) -> 2 (LIBERATE_FOUNDER).
    captured.identity.original_owner = 2;
    captured.identity.owner_before_occupation = 1;
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{2},
          "NEUTRAL LIBERATE_CITY liberates to allied major founder");

    // NEUTRAL (0) + original owner 1 (not allied major, != justConqueredFrom=3) falls through to allied previous owner 2 -> 1!
    captured.identity.original_owner = 1;
    captured.identity.owner_before_occupation = 2;
    f.world.state(captured).activation.SetJustConqueredFrom(3);
    check(ai.DisposeOfCapturedCity(&captured) == CityDisposition{1},
          "unallied major founder falls through to allied previous owner");

    f.game.player_lifecycle.diplomacy = nullptr;
    f.game.map_instance = nullptr;
    owner.roster = nullptr;
    ai.Uninitialize();
    context.global_ai.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentGame = savedGame;
}

void makePromise() {
    using GameCore::PromiseTypes;
    using GameCore::AI::Control::ControlPriority;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;

    Fixture f;
    f.defs.terrains = PlotRows::terrains({{100, false}});
    f.plots.plots.resize(f.map.GetPlotCount());
    for (auto& tile : f.plots.plots) tile.terrain = 0;
    GameCore::Map::Improvement::Builder builder{f.cities, f.plots};
    Wonders::World wonders{builder};
    GameCore::Map::Instance mapInstance{f.map, wonders};
    f.game.map_instance = &mapInstance;

    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto addUnitDef = [](unsigned index, const char* name, bool settler, bool archaeologist) {
        auto row = std::make_unique<def::Unit>();
        row->SetCollectionIndex(index);
        row->SetUnitType(name);
        row->SetIsFoundCity(settler);
        row->SetIsExtractsArtifacts(archaeologist);
        const_cast<def::UnitCollection&>(rows::GetUnitDefinitions()).push_back(std::move(row));
    };
    addUnitDef(0, "UNIT_SETTLER", true, false);
    addUnitDef(1, "UNIT_ARCHAEOLOGIST", false, true);
    addUnitDef(2, "UNIT_SPY", false, false);

    GameCore::Game::GlobalParameters params{};
    params.Initialize(nullptr); // CITY_MIN_DISTANCE_FOR_INCURSION defaults to 8.
    auto* savedParams = std::exchange(GameCore::Context::Globals::ms_pkParameters, &params);
    GameCore::Game::Instance active;
    active.global_ai = &context.global_ai;
    auto* savedGame = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
    context.global_ai.Initialize();

    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.game = &f.game;
    owner.ever_alive = true;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    f.game.player_to_index[1] = f.game.player_to_id[1] = 1;
    f.game.player_to_index[2] = f.game.player_to_id[2] = 2;

    Roster roster0{f.source};
    owner.roster = &roster0;
    auto& ai = f.world.diplomacy.at(0);
    owner.m_pkDiplomaticAi = &ai;
    ai.Initialize(&owner);

    // Wire BehaviorTree::Manager, Military (operations), and Targets (known cities).
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    owner.ai_control = &control;
    GameCore::AI::BehaviorTree::Manager btManager;
    btManager.grants = &f.grants;
    owner.behavior_trees = &btManager;
    btManager.Initialize(&owner);

    GameCore::AI::Military military;
    owner.military_ai = &military;

    GameCore::AI::Targets targets;
    owner.external_targets = &targets;
    for (int id : {1, 2}) {
        auto& known = targets.EditKnowledgeBase().m_knownCities.emplace_back();
        known.m_id = GameCore::Player::CityID{PlayerTypes{id}, 1};
        known.m_location = {10 * id, 8};
    }

    // Give the settler and archaeologist units distinct tree targets.
    //  - settlerNear: target {18, 8} (distance 8 <= 8 from player 1's city at {10, 8}) -> destroyed
    //  - settlerFar:  target {21, 8} (distance 11 > 8 from player 1, distance 1 from player 2) -> untouched
    //  - archMatch:   trigger Plot owned by player 1 -> destroyed
    //  - archOther:   trigger Plot owned by player 2 -> untouched
    auto& grantPlayer = f.grants.State(0);
    auto makeUnit = [&](Hash id, Int unitType, unsigned btId, PlotCoord loc) -> GameCore::Unit::Instance& {
        auto* u = grantPlayer.CreateAt(id);
        u->owner = 0;
        u->type = unitType;
        u->SetAiController(btId);
        u->operations.SetLocation(loc);
        return *u;
    };

    auto& treeNear = btManager.install(10, "SettleNear", 0, ControlPriority{1});
    auto& treeFar = btManager.install(11, "SettleFar", 0, ControlPriority{1});
    auto& treeNoOp = btManager.install(12, "SettleNoOp", 0, ControlPriority{1});
    auto& treeArchMatch = btManager.install(20, "ArchMatch", 0, ControlPriority{1});
    auto& treeArchOther = btManager.install(21, "ArchOther", 0, ControlPriority{1});
    auto& treeArchNull = btManager.install(22, "ArchNull", 0, ControlPriority{1});

    auto& opNear = military.install(100, owner);
    opNear.SetTargetAndRallyPoints({18, 8}, {18, 8});
    treeNear.editOperationId() = 100;

    auto& opFar = military.install(101, owner);
    opFar.SetTargetAndRallyPoints({21, 8}, {21, 8});
    treeFar.editOperationId() = 101;

    makeUnit(1, 0, 10, {5, 5});
    makeUnit(2, 0, 11, {5, 5});
    makeUnit(3, 0, 12, {5, 5});
    makeUnit(4, 1, 20, {5, 5});
    makeUnit(5, 1, 21, {5, 5});
    makeUnit(6, 1, 22, {5, 5});

    // Set plot owners for spy & archaeologist trigger plots.
    const auto plotP1Idx = f.map.GetPlotIndex({10, 8});
    const auto plotP2Idx = f.map.GetPlotIndex({20, 8});
    f.plots.plots.at(plotP1Idx).owner = 1;
    f.plots.plots.at(plotP2Idx).owner = 2;
    auto viewP1 = mapInstance.View(plotP1Idx);
    auto viewP2 = mapInstance.View(plotP2Idx);
    treeArchMatch.editTrigger().Plot = &viewP1;
    treeArchOther.editTrigger().Plot = &viewP2;
    treeArchNull.editTrigger().Plot = nullptr;

    // Spy units + operation queues.
    struct NullOpEffects final : Simulation::SkipTurn::Effects {
        std::optional<bool> CanStartOperation(std::int32_t, std::int32_t, std::int32_t) override { return std::nullopt; }
        void Send(std::int32_t, Simulation::Movement::Id, Simulation::SkipTurn::Event) override {}
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(std::int32_t) override {}
    } opEffects;
    Simulation::SkipTurn::Context opContext{};
    opContext.map = &f.map;
    opContext.skip_id = 5;
    Simulation::Movement::Unit moverActive{}, moverIdle{}, moverOther{};

    auto& spyActive = makeUnit(7, 2, 0xffffffffu, {10, 8});
    spyActive.operations.espionage_operation = 5;
    spyActive.operations.queue.emplace_back(5, 1, 0, -1);

    auto& spyIdle = makeUnit(8, 2, 0xffffffffu, {10, 8});
    spyIdle.operations.espionage_operation = -1;
    spyIdle.operations.queue.emplace_back(5, 1, 0, -1);

    auto& spyOther = makeUnit(9, 2, 0xffffffffu, {20, 8});
    spyOther.operations.espionage_operation = 5;
    spyOther.operations.queue.emplace_back(5, 1, 0, -1);

    GameCore::Unit::Operations::Manager mgrActive{moverActive, spyActive.operations, nullptr, opContext, opEffects};
    GameCore::Unit::Operations::Manager mgrIdle{moverIdle, spyIdle.operations, nullptr, opContext, opEffects};
    GameCore::Unit::Operations::Manager mgrOther{moverOther, spyOther.operations, nullptr, opContext, opEffects};
    GameCore::Unit::Manager unitLifetime{f.cities};
    Simulation::FormationCommands::State formations{unitLifetime, {}, [&](GameCore::Unit::Instance& u) -> GameCore::Unit::Operations::Manager& {
        if (&u == &spyActive) return mgrActive;
        if (&u == &spyIdle) return mgrIdle;
        return mgrOther;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager unitCommands;
    unitCommands.worlds.formation = &formations;
    f.game.commands = &unitCommands;

    // 0. Unknown promise -> nothing touched.
    ai.MakePromise(PlayerTypes{1}, PromiseTypes{0x12345678});
    check(!treeNear.markedForDestroy() && !treeArchMatch.markedForDestroy() && !spyActive.operations.queue.empty(),
          "unknown promise leaves units and trees untouched");

    // 1. PROMISE_DONT_SETTLE_TOO_NEAR (0xfadf5055)
    ai.MakePromise(PlayerTypes{1}, PromiseTypes{int(0xfadf5055u)});
    check(treeNear.markedForDestroy() && !treeFar.markedForDestroy() && !treeNoOp.markedForDestroy() &&
          !treeArchMatch.markedForDestroy() && !spyActive.operations.queue.empty(),
          "settle promise destroys only settler tree within incursion distance of toPlayer");

    // 2. PROMISE_DONT_SPY (0xc298a89c)
    ai.MakePromise(PlayerTypes{1}, PromiseTypes{int(0xc298a89cu)});
    check(spyActive.operations.queue.empty() && !spyIdle.operations.queue.empty() && !spyOther.operations.queue.empty(),
          "spy promise clears only active spy operations on toPlayer's plots");

    // 3. PROMISE_DONT_DIG_ARTIFACTS (0x1347b09f)
    ai.MakePromise(PlayerTypes{1}, PromiseTypes{int(0x1347b09fu)});
    check(treeArchMatch.markedForDestroy() && !treeArchOther.markedForDestroy() && !treeArchNull.markedForDestroy(),
          "artifact promise destroys only archaeologist trees targeting toPlayer's plots");

    f.game.commands = nullptr;
    f.game.map_instance = nullptr;
    owner.external_targets = nullptr;
    owner.military_ai = nullptr;
    owner.behavior_trees = nullptr;
    owner.roster = nullptr;
    ai.Uninitialize();
    btManager.Uninitialize();
    owner.ai_control = nullptr;
    context.global_ai.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentGame = savedGame;
    GameCore::Context::Globals::ms_pkParameters = savedParams;
}

} // namespace

int main() {
    try {
        TestCityInitializationBase();
        TestCityInitializationParameters();
        {
            Fixture f;
            Roster roster{f.source};
            auto& local = f.create(0, center, true);
            auto& foreign = f.create(1, {21, 8});
            auto* captured = f.world.Transfer(foreign, 0, cultural);
            check(captured && GetOriginalOwner(*captured) == 1 && captured->key.owner == 0,
                  "transfer preserves the founder before counting original AI cities");
            TestOriginalAICities(f.game, *captured, local);
        }
        TestDiplomaticActionContract();
        TestDiplomaticActionEvaluators();
        TestDiplomaticActionHandler();
        TestDiplomaticAllianceEvaluators();
        TestDiplomaticAccessEvaluators();
        checkProposeDealEvaluator();
        checkProposePeaceEvaluator();
        diplomaticDefense();
        freeCityDefenseActivation();
        diplomaticValues();
        disposeCapturedCity();
        makePromise();
        stockContact();
        warEvaluators();
        influenceModifiers();
        occupation();
        palace_works();
        transfer_snapshots();
        move_capital();
        capital_production();
        destroy_and_relocate();
        registered_parks();
        destroy_by_district();
        loyalty();
        forecast();
        tradeLifecycle();
        amenityDeductions();
        transferCityBuild();
        transfer();
        transfer_culture();
        transfer_gold();
        building_components();
        citizen_components();
        citizen_transfer();
        captured_buildings();
        captured_districts();
        capture_religion();
        pressure_and_failure();
        commands();
        captured_rules();
        keep_branches();
        base_destroy_commands();
        liberation_commands();
        removal();
        conquest_requirements();
        building_replacements();
        building_and_district_cleanup();
        coastal_cleanup();
        naval_displacement();
        archived_dispositions();
        rebellion();
        ai_decisions();
        city_manager_lifecycle();
        city_manager_bans();
        district_manager_lifecycle();
        player_views();
        player_city_list();
        player_unit_list();
        city_list_teardown();
        player_unit_placement();
        player_unit_modifiers();
        player_district_list();
        district_modifiers();
        player_yields();
        activation();
        dark_age();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
