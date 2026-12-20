#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "ThresholdFixture.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Standing.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Int = std::int32_t;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Side {
    GameCore::Player::Instance player;
    Score::Player score;
    PlayerView view{.player = player, .stats = &score};
    GameCore::Player::Congress congress;
    GameCore::Player::Treasury treasury;
    GameCore::Player::Stats stats{treasury, congress};
    GameCore::Map::Player::Visibility::Instance visibility;
    Int tourism = 0;

    explicit Side(Int id) : treasury(id) {
        player.id = score.id = congress.id = id;
        visibility.Initialize(nullptr, id, 12, 2, false, false);
    }
};

struct Fixture {
    Side context{0}, subject{1};
    GameCore::Game::DiplomaticRelations relations{2};
    Int turn = 0;
    RelationQueries world{relations, turn, {}, [](Int) { return true; }};
    PlayerSignals signals;
    Parameters parameters{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                          std::make_shared<ModifierObject>(1)};
    Side& side(Int id) { return id == 0 ? context : subject; }
    PlayerQueries players{signals,
        [](const Object& obj) -> std::optional<Int> {
            if (!obj) return std::nullopt;
            return obj->GetInstanceId();
        },
        [this](Int id) { return &side(id).view; }};
    StandingQueries data{world,
        [this](Int id) -> const GameCore::Player::Stats& { return side(id).stats; },
        [this](Int id) -> GameCore::Map::Player::Visibility::Instance& { return side(id).visibility; },
        [this](Int id) { return side(id).tourism; }};

    void refresh() { world.started.Emit(&context.view); }
};

void standings() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    GameEffects::Requirements::PlayerDiploVPLead victory(f.players, f.data);
    GameEffects::Requirements::PlayerFavorLead favor(f.players, f.data);
    GameEffects::Requirements::PlayerPillageLead pillage(f.players, f.data);
    GameEffects::Requirements::PlayerTourismLead tourism(f.players, f.data);
    GameEffects::Requirements::PlayerExplorationLead exploration(f.players, f.data, {.ratio_q8 = 512});
    for (GameEffects::Requirements::SimpleRequirement* rule : std::array<GameEffects::Requirements::SimpleRequirement*, 5>{
             &victory, &favor, &pillage, &tourism, &exploration}) {
        check(rule->Initialize(f.parameters) && !rule->IsMet(), "zero standings");
    }
    a.stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(2 * 256 + 255));
    b.stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>(3));
    a.congress.favor = 1000;
    b.congress.favor = 1297;
    a.score.tiles_pillaged = 20;
    b.score.tiles_pillaged = 26;
    a.tourism = 300 * 256 + 255;
    b.tourism = 400 * 256;
    for (unsigned i = 0; i < 10; ++i) {
        if (i < 5) a.visibility.SetGroupRevealed(Visibility::combined, i, true);
        b.visibility.SetGroupRevealed(Visibility::combined, i, true);
    }
    f.world.started.Emit(&b.view);
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "subject turn ignored");
    f.refresh();
    check(favor.IsMet() && pillage.IsMet() && victory.IsMet() && tourism.IsMet() &&
          exploration.IsMet(), "context turn refreshes signed and unsigned measurements");
    b.congress.favor = 1296;
    b.score.tiles_pillaged = 25;
    b.stats.ChangeDiplomaticVictoryPoints().SetMaxValue(FixedPointT<8>::FromRaw(3 * 256 - 1));
    b.tourism--;
    b.visibility.SetGroupRevealed(Visibility::combined, 9, false);
    f.refresh();
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "Q8 defaults and integer thresholds");
    GameEffects::Requirements::PlayerPillageLead reversed(f.players, f.data, {.ratio_q8 = -512});
    a.score.tiles_pillaged = 50;
    check(reversed.Initialize(f.parameters) && reversed.IsMet(), "negative ratio swaps sides");
    a.score.tiles_pillaged = -10;
    b.score.tiles_pillaged = 0;
    check(reversed.Test() == GameEffects::RequirementState::NotMet, "neither count is positive");
    GameEffects::Requirements::PlayerTourismLead ratio(f.players, f.data, {.ratio_q8 = 512});
    a.tourism = 150 * 256 + 1;
    b.tourism = 300 * 256;
    check(ratio.Initialize(f.parameters) && !ratio.IsMet(), "tourism ratio retains fractions");
    b.tourism += 2;
    check(ratio.Test() == GameEffects::RequirementState::Met, "tourism ratio equality");
}

void live_tourism() {
    Fixture f;
    Test::ConstructionFixture cities;
    cities.cities.BindPlotYields(cities.yields);
    Tourism::Rules rules{cities.cities};
    auto& record = cities.cities.players[1].cities.try_emplace(45, WorkerCityID{1, 45},
        cities.grants.State(1).religion).first->second;
    Tourism::City city{record, rules};
    record.EditCulture().ChangeTourismFromGreenEnergyModifier(100);
    record.turn.power.m_xFreePower.raw = 100 * 256;
    Tourism::Player home{0}, away{1, {&city, 1}};
    f.data.tourism = {&home, &away};
    GameEffects::Requirements::PlayerTourismLead lead(f.players, f.data);
    check(lead.Initialize(f.parameters) && lead.IsMet(), "live green power reaches tourism threshold");
    record.queue.effects.delayed_death = true;
    f.refresh();
    check(!lead.IsMet(), "delayed city death removes tourism before next comparison");
}

void economy() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    GameEffects::Requirements::PlayerIncomeLead income(f.players, f.data, {.ratio_q8 = 512});
    GameEffects::Requirements::PlayerYieldLead yield(f.players, f.data, {.ratio_q8 = 512, .type = 2});
    GameEffects::Requirements::PlayerMilitaryStrengthLead military(f.players, f.data, {.ratio_q8 = -384, .type = 1});
    check(income.Initialize(f.parameters) && yield.Initialize(f.parameters) &&
          military.Initialize(f.parameters) && !income.IsMet() && !yield.IsMet() &&
          !military.IsMet(), "empty economy");
    a.stats.history.strength[1] = 15;
    b.stats.history.strength[1] = 10;
    a.stats.yields_q8[2] = 4 * 256;
    b.stats.yields_q8[2] = 8 * 256 + 1;
    (void)a.treasury.DoTaxForGold({.tokens_q8 = 5 * 256});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256});
    f.world.started.Emit(nullptr);
    f.world.started.Emit(&b.view);
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "unrelated start");
    f.refresh();
    check(income.IsMet() && military.IsMet() && yield.IsMet(),
          "arithmetic shift of negative yield difference precedes abs");
    b.stats.yields_q8[2]--;
    a.stats.history.strength[1]--;
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256 - 1});
    f.refresh();
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "thresholds fail by one");
    GameEffects::Requirements::PlayerIncomeLead zero(f.players, f.data);
    GameEffects::Requirements::PlayerIncomeLead reversed(f.players, f.data, {.ratio_q8 = -512});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = -256});
    check(zero.Initialize(f.parameters) && !zero.IsMet() &&
          reversed.Initialize(f.parameters) && reversed.IsMet(), "negative income opposite a gain");
    a.stats.history.military = 35;
    a.stats.history.gold_strength = 10;
    b.stats.history.military = 30;
    GameEffects::Requirements::PlayerMilitaryStrengthLead total(f.players, f.data, {.ratio_q8 = 307});
    check(total.Initialize(f.parameters) && total.IsMet(), "total military excludes gold strength");
    GameEffects::Requirements::PlayerYieldLead bad(f.players, f.data);
    check(bad.Initialize(f.parameters) && !bad.IsMet(), "missing yield row");
}

struct Town {
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    City city{1, 0};
    GameCore::City::Citizens citizens;
    GameCore::City::Buildings buildings{{{0}}};
    GameCore::City::BuildQueue queue;
    PlotYield::CityState state{{1, 9}, 0, &buildings};
    CityYields yields{city, citizens, queue, rules, state};
    Score::CityView view{city, buildings};
    const CityYields* ptr = &yields;

    void bind(Side& side) {
        side.score.cities = {&view, 1};
        side.stats.cities = {&ptr, 1};
    }
};

void achievements() {
    Fixture f;
    Town a, b;
    a.bind(f.context);
    b.bind(f.subject);
    Score::BuildingDefinition defs[]{{true}, {true}, {false}};
    f.context.score.building_definitions = f.subject.score.building_definitions = defs;
    a.buildings.entries = {{0}, {}, {2}};
    b.buildings.entries = {{0}, {}, {2}};
    GameEffects::Requirements::PlayerBuiltWonder wonder(f.players, f.data, {.ratio_q8 = 512});
    GameEffects::Requirements::PlayerBuiltWonder reversed(f.players, f.data, {.ratio_q8 = -256});
    check(wonder.GetTypeName() == "REQUIREMENT_PLAYER_BUILT_WONDER" &&
          wonder.Initialize(f.parameters) && !wonder.IsMet() &&
          reversed.Initialize(f.parameters) && reversed.IsMet(), "wonder ratio directions");
    WorkerCityID own{1, 3}, other{2, 3};
    b.buildings.entries[1].location = 1;
    f.signals.building.Emit(nullptr, 1, 1, true);
    f.signals.building.Emit(&own, 1, 256, true);
    f.signals.building.Emit(&own, 2, 1, true);
    f.signals.building.Emit(&other, 1, 1, true);
    check(!wonder.IsMet() && wonder.Test() == GameEffects::RequirementState::Met, "owner, wonder and low count byte");
    f.signals.building.Emit(&own, 1, 1, false);
    check(wonder.IsMet() && !reversed.IsMet(), "exact double");
    a.buildings.entries.clear();
    b.buildings.entries.clear();
    wonder.OnBuildingCompleted(own);
    check(!wonder.IsMet(), "neither side has a wonder");

    GameCore::Game::GreatPeople game;
    game.classes.resize(1);
    game.individuals = {{-1, 2}, {0, 2}};
    game.present = {{0, -1, 1, 2, 17}};
    GreatPeople::Player owner{.id = 0, .alive = true, .can_earn_great_people = true,
        .has_spawn_location = [](Int) { return true; }};
    GameCore::Player::GreatPeoplePoints points(game, &owner);
    f.data.people = &game;
    f.data.points[0] = &points;
    GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass eligible(f.players, f.data, {.type = 0});
    GameEffects::Requirements::PlayerGotGreatPerson count(f.players, f.data, {.minimum_q8 = 511, .ratio_q8 = 512});
    GameEffects::Requirements::PlayerGotGreatPerson negative(f.players, f.data, {.ratio_q8 = -256});
    f.context.score.great_people = f.subject.score.great_people = &game.past;
    check(eligible.GetTypeName() == "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS" &&
          count.GetTypeName() == "REQUIREMENT_PLAYER_GOT_GREAT_PERSON" &&
          eligible.Initialize(f.parameters) && eligible.IsMet() &&
          count.Initialize(f.parameters) && !count.IsMet() &&
          negative.Initialize(f.parameters) && !negative.IsMet(), "availability and empty timeline");
    game.past.timeline = {{0, 0}, {0, 1}};
    check(negative.Test() == GameEffects::RequirementState::NotMet, "default minimum delta one");
    game.past.timeline.push_back({0, 1});
    owner.has_spawn_location = [](Int) { return false; };
    StandingUnit foreign{2, 0}, unit{1, 1};
    f.data.great_person.Emit(nullptr, 0, 0, 0);
    check(eligible.IsMet() && !count.IsMet(), "null creation");
    f.data.great_person.Emit(&unit, 0, 0, 0);
    check(eligible.IsMet() && eligible.Test() == GameEffects::RequirementState::NotMet && count.IsMet(), "class from unit, count from history");
    game.past.timeline = {{0, 0}, {0, 0}, {0, 1}};
    f.data.great_person.Emit(&foreign, 0, 0, 0);
    check(!eligible.IsMet() && count.IsMet() && !negative.IsMet(), "any owner triggers class availability only");
    count.OnGreatPersonGained(unit);
    negative.OnGreatPersonGained(unit);
    check(!count.IsMet() && negative.IsMet(), "negative ratio");
    owner.has_spawn_location = [](Int) { return true; };
    eligible.OnGreatPersonCreated(&foreign);
    check(eligible.IsMet(), "spawn restored");
}

void militaryThreshold() {
    using GameCore::Context::Globals;
    using Rule = GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits;
    struct Restore {
        GameCore::Context::Instance* context = Globals::GetContext();
        GameCore::Game::Instance* game = Globals::GetGame();
        ~Restore() {
            Globals::ms_pkCurrentContext = context;
            Globals::ms_pkCurrentGame = game;
        }
    } restore;
    Components::Context parent;
    Components::Game components{parent, {}};
    GameCore::Game::Instance active;
    auto fixture = std::make_unique<Test::PlayerAmountFixture>();
    auto& f = *fixture;
    active.components = f.game.components = &components;
    active.effects = &f.effects;
    Globals::ms_pkCurrentGame = &active;
    GameCore::Player::Congress congress;
    auto stats = GameCore::Player::Stats::Construct(f.roster.grants, congress);
    f.roster.grants.statistics = &stats;
    auto owner = f.objects.MakeObject(&f.game.players[0]);
    auto city = f.objects.MakeObject(&f.city);
    auto& signals = f.game.GetSignals();
    auto& system = f.effects.GetRequirementSystem();
    constexpr auto type = "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS";
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_PLAYER_HAS_SMALL_MILITARY", GameCore::Utilities::MakeHash(type));
    definition->inverse = true;
    definition->arguments.emplace_back("Amount", "10", "ARGTYPE_IDENTITY", "", "");
    system.AddRequirementDefinition(definition);
    const auto* factory = system.library.GetRequirementFactoryByType(definition->type);
    check(factory && std::string_view(factory->GetTypeName()) == type, "military requirement factory");

    f.grants.types.resize(4);
    f.grants.types[0].combat = 20;
    f.grants.types[1].ranged = 10;
    f.grants.types[2].bombard = 5;
    for (int i = 0; i < 8; ++i) check(f.grants.Create(0, 0), "create combat unit");
    auto* bombard = f.grants.Create(0, 2, Initialization::none, {.starts_levied = true});
    check(bombard && bombard->IsCombat() && stats.GetNumCombatUnits() == 9, "levied bombard counts");
    auto troops = std::dynamic_pointer_cast<Rule>(system.GetRequirement(owner, city, definition->id));
    check(troops && troops->IsMet() && troops->Test() == GameEffects::NotMet &&
          system.GetRequirement(owner, city, definition->id) == troops, "nine units, cached inverted requirement");
    int changes = 0;
    troops->GetOnStateChanged().Subscribe([&](auto*, auto, auto) { ++changes; });
    auto* civilian = f.grants.Create(0, 3);
    auto* foreign = f.grants.Create(1, 0);
    check(civilian && !civilian->IsCombat() && foreign && foreign->IsCombat(), "civilian and foreign military");
    // Make the cached state stale so an unfiltered invalidation would be observable.
    troops->ForceState(GameEffects::NotMet);
    signals.unit_created.Emit(nullptr, nullptr);
    signals.unit_destroyed.Emit(nullptr);
    signals.unit_created.Emit(civilian, &f.city);
    signals.unit_created.Emit(foreign, nullptr);
    f.cities.DelayedDestroy(civilian);
    f.cities.Destroy(foreign);
    check(!troops->IsMet() && changes == 0, "null, foreign and noncombat signals ignored");
    troops->OnUnitCreatedOrDestroyed(bombard);
    check(troops->IsMet() && changes == 1, "direct combat invalidation");
    auto* tenth = f.grants.Create(0, 1, f.city.key.id);
    check(tenth && tenth->IsCombat() && !troops->IsMet() && troops->Test() == GameEffects::Met &&
          changes == 2, "tenth unit is ranged and closes the gate");
    f.cities.DelayedDestroy(tenth);
    check(troops->IsMet() && changes == 3 && stats.GetNumCombatUnits() == 9 &&
          f.roster.grants.FindByID(tenth->id) == tenth, "destruction counts before slot removal");
    f.cities.Destroy(tenth);
    check(changes == 3, "final removal leaves the gate open");
    troops.reset();
    check(signals.unit_created.Empty() && signals.unit_destroyed.Empty(), "both military handles released");

    Rule direct;
    auto args = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    GameEffects::RequirementParameters params(f.effects, args, owner, city);
    check(direct.Initialize(params) && direct.IsMet(), "missing Amount defaults to zero");
    args->arguments.emplace_back("Amount", "9.75");
    check(direct.Initialize(params) && direct.IsMet(), "AsInt truncates Q8 Amount");
    f.game.player_to_index[0] = -1;
    check(direct.Test() == GameEffects::NotMet, "missing context player fails");
}

void walls() {
    Fixture f;
    Town town;
    town.bind(f.subject);
    town.buildings.entries = {{0, 0, true}, {}, {0}, {0}};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    techs.definitions = {{1}};
    civics.definitions = {{1}};
    Simulation::Test::SetResearchNodes(techs, {{0}});
    Simulation::Test::SetResearchNodes(civics, {{0}});
    GameCore::Player::Techs tech(techs);
    GameCore::Player::Culture culture(civics);
    tech.acquired = {true};
    culture.acquired = {false};
    f.context.view.techs = &tech;
    f.context.view.culture = &culture;
    f.players.technologies = &techs;
    f.players.civics = &civics;
    WallDefinition defs[]{{0, 100}, {1, 50, 0, 0}, {2, 0}, {3, {}}};
    auto game = std::make_unique<Test::ThresholdFixture>();
    auto& signals = game->game.GetSignals();
    GameCore::City::Instance subject({1, 1}, game->grants.State(1).religion);
    auto& context = game->city;
    using Rule = GameEffects::Requirements::PlayerWallThreshold;
    auto initialize = [&](const std::shared_ptr<Rule>& rule, const char* level, bool above) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        definition->arguments = {{"AverageWallLevelThreshold", level}};
        if (!above) definition->arguments.emplace_back("AboveThreshold", "false");
        return rule->Initialize(GameEffects::RequirementParameters(game->effects, definition,
            std::make_shared<ModifierObject>(0), std::make_shared<ModifierObject>(1)));
    };
    auto high = std::make_shared<Rule>(f.players, f.data);
    auto low = std::make_shared<Rule>(f.players, f.data);
    auto equal = std::make_shared<Rule>(f.players, f.data);
    auto below = std::make_shared<Rule>(f.players, f.data);
    check(initialize(high, "1.5", true), "initial wall subscriptions");
    check(high->GetTypeName() == "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD" &&
          initialize(high, "1.5", true) && !high->IsMet() && initialize(low, "1.5", false) &&
          !low->IsMet(), "empty definitions");
    f.data.walls = defs;
    signals.city_built.Emit(&context, true);
    signals.city_destroyed.Emit(&context);
    signals.building_constructed.Emit(&context, 1, 2, true);
    signals.building_destroyed.Emit(&context, 1, 2, true);
    signals.building_pillage_changed.Emit(&context, 1, false);
    check(!high->IsMet() && high->Test() == GameEffects::RequirementState::Met, "context city does not invalidate");
    signals.city_built.Emit(&subject, false);
    check(high->IsMet() && !low->IsMet() && initialize(equal, "2", true) && !equal->IsMet() &&
          initialize(below, "2", false) && !below->IsMet(), "one unlocked type, strict equality");
    culture.acquired[0] = true;
    signals.building_pillage_changed.Emit(&subject, 0, true);
    check(!high->IsMet() && low->IsMet(), "pillaged building counts, both prerequisites met");
    tech.acquired[0] = false;
    signals.city_destroyed.Emit(nullptr);
    signals.building_constructed.Emit(nullptr, 0, 0, true);
    signals.building_destroyed.Emit(nullptr, 0, 0, true);
    signals.building_pillage_changed.Emit(nullptr, 0, true);
    check(!high->IsMet(), "missing event cities ignored");
    signals.building_constructed.Emit(&subject, 2, 0, false);
    check(high->IsMet(), "tech prerequisite checked, any building triggers");
    town.buildings.entries[1].location = 1;
    signals.building_constructed.Emit(&subject, 1, 1, true);
    check(equal->IsMet(), "locked types still count in the numerator");
    town.buildings.entries[0].location = -1;
    signals.building_destroyed.Emit(&subject, 0, -1, true);
    check(!equal->IsMet() && high->IsMet(), "removal recount");
    defs[0].hit_points = -1;
    high->OnBuildingPillageChanged(&subject, 1, false);
    check(!high->IsMet() && low->Test() == GameEffects::RequirementState::NotMet, "no available type");
    defs[0].hit_points = 100;
    high->OnBuildingConstructed(&subject, 0, 1, true);
    check(high->IsMet(), "direct construction");
    f.subject.score.cities = {};
    signals.city_destroyed.Emit(&subject);
    check(!high->IsMet() && !low->IsMet(), "no cities");
    town.bind(f.subject);
    high->OnCityBuilt(&subject);
    check(high->IsMet(), "direct foundation");
    town.buildings.entries.clear();
    high->OnBuildingDestroyed(&subject, 1, 1, false);
    low->OnCityDestroyed(&subject);
    check(!high->IsMet() && low->IsMet(), "zero built");
    std::weak_ptr observer = high;
    high.reset();
    check(observer.expired(), "wall callbacks do not own requirement");
    low.reset();
    below.reset();
    equal.reset();
    check(signals.city_built.Empty() && signals.city_destroyed.Empty() &&
          signals.building_constructed.Empty() && signals.building_destroyed.Empty() &&
          signals.building_pillage_changed.Empty(), "release all five wall subscriptions");
    signals.city_built.Emit(&subject, true);
}

void cities() {
    Fixture f;
    Town a, b;
    WorkerCityID own{0, 11}, other{1, 23}, foreign{2, 9};
    GameEffects::Requirements::PlayerHappinessLead happiness(f.players, f.data, {.ratio_q8 = 384});
    GameEffects::Requirements::PlayerPopulationLead population(f.players, f.data, {.ratio_q8 = -512});
    check(happiness.Initialize(f.parameters) && population.Initialize(f.parameters) &&
          !happiness.IsMet() && !population.IsMet(), "unsettled players");
    a.bind(f.context);
    b.bind(f.subject);
    a.city.population = 10;
    b.city.population = 5;
    f.signals.built.Emit(nullptr, true);
    check(!population.IsMet(), "null city ignored");
    f.signals.built.Emit(&foreign, false);
    check(population.IsMet(), "any new city refreshes population");
    a.city.population = 9;
    f.data.population.Emit(&other, -1);
    check(!population.IsMet(), "population changed");
    a.yields.happiness = Happiness::Content;
    b.yields.happiness = Happiness::Ecstatic;
    f.signals.building.Emit(&foreign, 0, 0, false);
    check(!happiness.IsMet(), "third party building ignored");
    f.signals.building.Emit(&own, 0, 0, false);
    check(happiness.IsMet(), "context construction");
    b.yields.happiness = Happiness::Happy;
    f.data.building_destroyed.Emit(&other, 0, 0, false);
    check(!happiness.IsMet(), "subject destruction");
    b.yields.happiness = Happiness::Ecstatic;
    f.data.building_pillaged.Emit(&other, 0, true);
    check(happiness.IsMet(), "pillage");
    f.subject.score.cities = {};
    f.data.district_constructed.Emit(&own, false);
    check(!happiness.IsMet(), "district refresh after losing final city");
    b.bind(f.subject);
    f.data.district_destroyed.Emit(&other);
    check(happiness.IsMet(), "district destruction");
    std::array views{b.view, b.view};
    f.subject.score.cities = views;
    check(happiness.Test() == GameEffects::RequirementState::NotMet, "happiness uses per-city averages");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlayerBuiltWonder(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerExplorationLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerIncomeLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerMilitaryStrengthLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerYieldLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerGotGreatPerson(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHappinessLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerPillageLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerPopulationLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerTourismLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerWallThreshold(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerDiploVPLead(f.players, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerFavorLead(f.players, f.data));
}

}

int main() {
    try {
        test_constructors();
        standings();
        live_tourism();
        economy();
        cities();
        achievements();
        militaryThreshold();
        walls();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
