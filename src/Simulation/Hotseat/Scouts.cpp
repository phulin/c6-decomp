#include "Simulation/Hotseat/Scouts.hpp"
#include "Simulation/BarbarianUnitEnd.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Rules/Movement/Definitions.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Serialization/GameStream.hpp"

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close_v2(sqlite3*);
}

namespace Simulation {
namespace {
namespace AI = GameCore::AI;
namespace mv = Movement;
namespace ops = SkipTurn;
using Unit = GameCore::Unit::Instance;
using Rules = GameCore::Rules::Players::Shared::Instance;
using Priority = AI::Control::ControlPriority;
using Hash = std::uint32_t;
using Id = std::int32_t;
constexpr mv::Parameters costs{1, 2, 2, 2};

// Base leaders.xml and tactics.xml, restricted to this scenario's one AI
// personality. Preserve the favored-item row order and default Value of zero.
// The SQL handlers own prepared statements which can outlive this adapter.
struct Catalog {
    GameCore::Context::Instance& context;
    std::unique_ptr<sqlite3, decltype(&sqlite3_close_v2)> db{nullptr, sqlite3_close_v2};

    Catalog(GameCore::Context::Instance& context, const NpcPlayer& barbarian) : context(context) {
        using namespace GameCore::Definition;
        using namespace GameCore::Definitions;
        sqlite3* raw{};
        const int status = sqlite3_open(":memory:", &raw);
        db.reset(raw);
        if (status || sqlite3_exec(raw, R"(
            CREATE TABLE Leaders(LeaderType, InheritFrom);
            CREATE TABLE LeaderTraits(LeaderType, TraitType);
            CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
            CREATE TABLE Difficulties(DifficultyType);
            CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
            CREATE TABLE AiFavoredItems(ListType, Item, Favored DEFAULT 1, Value DEFAULT 0, StringVal, TooltipString);
            CREATE TABLE AllowedMoves(AllowedMoveType, Value, IsHomeland, IsTactical);
            CREATE TABLE AgendaTraits(AgendaType, TraitType);
            INSERT INTO Leaders VALUES ('LEADER_BARBARIAN',NULL);
            INSERT INTO LeaderTraits VALUES ('LEADER_BARBARIAN','TRAIT_LEADER_BARBARIAN');
            INSERT INTO AiLists VALUES ('Default Barbarian HL','TRAIT_LEADER_BARBARIAN','Homeland',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems(ListType,Item) VALUES
                ('Default Barbarian HL','Plunder Trader'), ('Default Barbarian HL','Move to Safety'),
                ('Default Barbarian HL','Explore Land'), ('Default Barbarian HL','End Turn');
            INSERT INTO AllowedMoves VALUES ('Move to Safety',1,1,1), ('Explore Land',2,1,0),
                ('End Turn',3,1,0), ('Plunder Trader',23,1,1);
        )", nullptr, nullptr, nullptr)) throw std::runtime_error("cannot load barbarian move definitions");

        auto& leaders = const_cast<LeaderCollection&>(GetLeaderDefinitions());
        auto leader = std::make_unique<Leader>();
        leader->SetCollectionIndex(0);
        leader->SetLeaderType("LEADER_BARBARIAN");
        leader->SetIsIsBarbarianLeader(true);
        leaders.push_back(std::move(leader));
        auto& moves = const_cast<AllowedMoveCollection&>(GetAllowedMoveDefinitions());
        auto connection = std::make_unique<Database::SQLiteConnection>(db.get());
        std::unique_ptr<Database::IDatabaseQuery1> query(connection->Query(
            "SELECT rowid, AllowedMoveType, Value, IsHomeland, IsTactical FROM AllowedMoves ORDER BY rowid", -1));
        if (!query) throw std::runtime_error("cannot read barbarian move definitions");
        while (query->Step()) {
            auto move = std::make_unique<AllowedMove>();
            move->SetCollectionIndex(moves.GetCount());
            move->SetDatabaseRowId(query->GetInt(0));
            move->SetAllowedMoveType(query->GetText(1));
            move->SetValue(query->GetInt(2));
            move->SetIsIsHomeland(query->GetBool(3));
            move->SetIsIsTactical(query->GetBool(4));
            moves.push_back(std::move(move));
        }
        auto& types = const_cast<TargetTypeCollection&>(GetTargetTypeDefinitions());
        for (auto name : {"TARGET_CIVILIAN", "TARGET_RELIGIOUS_UNIT", "TARGET_TRADER", "TARGET_LOW_PRIORITY_UNIT",
                          "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT", "TARGET_BARBARIAN_CAMP",
                          "TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_ENEMY_PASSIVE_DISTRICT", "TARGET_NEUTRAL_CITY",
                          "TARGET_MY_CITY", "TARGET_ALLY_SUPPORT", "TARGET_ENEMY_IMPROVEMENT", "TARGET_GOODY_HUT",
                          "TARGET_AIR_UNIT", "TARGET_NEUTRAL_CIVILIAN"}) {
            auto target = std::make_unique<TargetType>();
            target->SetTargetType(name);
            target->SetCollectionIndex(types.GetCount());
            types.push_back(std::move(target));
        }
        auto& units = const_cast<UnitCollection&>(GetUnitDefinitions());
        for (const auto& row : barbarian.definitions) {
            auto unit = std::make_unique<GameCore::Definition::Unit>();
            unit->SetUnitType(row.name.c_str());
            unit->SetCollectionIndex(units.GetCount());
            unit->SetDomain("DOMAIN_LAND");
            unit->SetFormationClass("FORMATION_CLASS_LAND_COMBAT");
            unit->SetCombat(row.combat);
            unit->SetRangedCombat(row.ranged_combat);
            unit->SetBaseMoves(row.base_moves);
            unit->SetBaseSightRange(2);
            unit->SetRange(row.ranged_combat ? 1 : 0);
            units.push_back(std::move(unit));
        }
        context.m_pGameplayDatabase = std::move(connection);
    }

    ~Catalog() { context.m_pGameplayDatabase.reset(); }
};
} // namespace

struct HotseatScouts::World final : ops::Effects {
    Catalog catalog;
    GameCore::Exports::Context& messages;
    GameCore::Map::IInstance& grid;
    GameCore::Map::Improvement::Builder& build;
    BarbarianUnitEnd& end;
    Initialization::StartingGrants& grants = build.game.grants;
    Initialization::Initializer& game = grants.game;
    GameCore::Player::Instance& player = game.players.at(end.player.id);
    CityTransfer::Roster& roster = *player.roster;
    AI::Control::Manager& control = player.GetAiControlManager();
    Wonders::World land{build};
    Harvest::World harvest{build, *game.visibility};
    GameCore::Map::Terrain::Builder terrain{harvest, land};
    GameCore::Map::Instance map{grid, terrain};
    ResourceClimate climate;
    GameCore::Game::Climate::Manager atmosphere{climate, &build.yields};
    RandomEvents::Manager events{atmosphere};
    GameCore::Game::Climate::ClimateData weather{events};
    GameCore::Map::Terrain::Manager terrainManager{atmosphere, &grid};
    DistrictConstruction::World sites{land, {}};
    GameCore::Game::DiplomaticRelations diplomacy;
    GameCore::Formation::Instance empty;
    Rules shared{grid, empty, roster.grants.movement.units, player.id, 0};
    CityRangeAttack::DistrictStrength strength{grants, shared};
    AI::InfluenceMap influence;
    AI::GrandStrategic strategy;
    AI::Targets targets;
    AI::Planning::Manager planning;
    AI::Homeland homeland;
    std::function<void()> deactivate, activate;
    std::vector<mv::Plot> plots;
    GameCore::Formation::Movement pool{{false, true}};
    UnitOperations::Definitions rows{{{ops::move_to_hash}, {ops::skip_hash}}};
    UnitOperations::Registry handlers{rows};
    FormationCommands::State state{end.lifetime, {}, [this](Unit& unit) -> auto& { return operations(unit); }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    UnitStart start;

    struct Experience {
        PlayerPromotions promotions;
        bool ready = false, notify = false;
        GameCore::Unit::Experience state;
        Experience(Unit& unit, GameCore::Random& random)
            : promotions{random, 5, {}, {}}, state(GameCore::Unit::Experience::Create(unit, promotions, ready, notify)) {}
    };
    std::map<Hash, Experience> experience;

    struct Actor {
        Unit& unit;
        mv::Player& owner;
        mv::Unit& moving;
        GameCore::Formation::Instance& group;
        ops::Context context;
        ops::FormationState formation;
        Rules placement;
        GameCore::Formation::Movement paths{{false, true}};
        ops::MoveServices services;
        GameCore::Unit::Operations::Manager manager;
        TurnUnit turn;
        Actor(World&, Unit&);
    };
    std::map<Hash, Actor> actors;

    World(GameCore::Context::Instance&, GameCore::Exports::Context&, GameCore::Map::IInstance&,
          GameCore::Map::Improvement::Builder&, BarbarianUnitEnd&);
    ~World();
    void initialize();
    GameCore::Unit::Operations::Manager& operations(Unit&);
    const mv::Plot& tile(PlotCoord);
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id id) override { messages.turns.UpdateEndTurnBlockingState(id, messages.effects); }
};

HotseatScouts::World::World(GameCore::Context::Instance& context, GameCore::Exports::Context& messages,
                           GameCore::Map::IInstance& grid, GameCore::Map::Improvement::Builder& build,
                           BarbarianUnitEnd& end)
    : catalog(context, end.player), messages(messages), grid(grid), build(build), end(end), plots(grid.GetPlotCount()) {
    game.map_instance = &map;
    atmosphere.Initialize(&weather);
    map.terrain_manager = &terrainManager;
    auto* area = map.areas.Add();
    area->plots = grid.GetPlotCount();
    auto* region = map.EditRegions().Add();
    region->ChangePlotCount(grid.GetPlotCount());
    region->SetArea(area->GetID());
    map.regions.owners.assign(grid.GetPlotCount(), region);
    pool.Initialize(grid);

    // Set the scenario's initial wars. No declaration event or treaty takes place.
    for (auto id : game.lists.alive) {
        if (id != player.id) diplomacy.war_types.at(diplomacy.index(player.id, id)) = 0;
        auto& slot = shared.players[id];
        slot.player = &grants.players.at(id).movement;
        slot.valid = slot.alive = slot.visibility = slot.enforces_borders = true;
        slot.team = game.GetTeam(id);
        slot.blocked_entry.resize(grants.types.size());
    }
    shared.relations = diplomacy;
    for (unsigned i = 0; i < grants.types.size(); ++i)
        shared.definitions[i] = {end.player.definitions.at(i).name, GameCore::Utilities::MakeHash("DOMAIN_LAND"),
                                 grants.types[i].formation_class};
    shared.visible = [this](Id id, PlotCoord pos) { return game.visibility->GetVisibility(id).IsVisible(pos); };
    handlers.Initialize();
    if (!GameCore::Unit::Operations::MoveTo::Register(handlers) ||
        !GameCore::Unit::Operations::SkipTurn::Register(handlers))
        throw std::logic_error("missing camp movement operations");
    commands.worlds.formation = &state;
    commands.Initialize();
}

void HotseatScouts::World::initialize() {
    if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
    if (game.config.participants.empty()) game.config.participants = game.lists.ever_alive;
    game.commands = &commands;
    game.operations = &handlers;
    grants.operation_definitions = &rows;
    grants.experience = [this](Unit& unit) -> auto& {
        return experience.try_emplace(unit.id, unit, game.gameplay).first->second.state;
    };
    start.Bind(roster, messages.effects);
    end.removed = [this](Hash id) {
        start.actors.erase(id);
        std::erase(control.units, &end.views.at(id));
        actors.erase(id);
        experience.erase(id);
    };
    influence.Initialize(&player);
    influence.bindGeneration(sites, diplomacy, &strength);
    player.influence_map = &influence;
    strategy.bind(player);
    player.external_targets = &targets;
    targets.relations = &diplomacy;
    targets.EditKnowledgeBase().Initialize(&player);
    auto& signals = player.GetSignals();
    activate = signals.turn_activate.Subscribe([this](int priority, bool first) {
        targets.DoTurnActivate(Priority{priority}, first, player, sites, strength);
    });
    deactivate = signals.turn_deactivate.Subscribe([this](int priority) {
        targets.UpdateKnowledgeBase(Priority{priority}, player, sites, strength);
    });
    planning.bindUnit = [this](auto& planner, Unit& unit) {
        // Failed placements remain on the roster until delayed death and never search.
        if (unit.operations.IsDelayedDeath()) {
            planner.bindPlacement(unit, grants, shared, plots);
            return;
        }
        auto& actor = actors.try_emplace(unit.id, *this, unit).first->second;
        actor.placement.relations = diplomacy;
        planner.bindPlacement(unit, grants, actor.placement, plots);
        planner.bindCombat(diplomacy, sites);
        actor.placement.plot = [this](PlotCoord p) -> const auto& { return tile(p); };
        planner.bindSearch(pool, game.visibility->GetVisibility(unit.owner), costs);
    };
    planning.Initialize(&player);
    control.initialized = true;
    homeland.Initialize(&player);
}

HotseatScouts::World::~World() {
    if (homeland.IsInitialized()) homeland.Uninitialize();
    control.initialized = false;
    planning.Uninitialize();
    if (activate) activate();
    if (deactivate) deactivate();
    player.external_targets = nullptr;
    player.grand_strategic_ai = nullptr;
    player.influence_map = nullptr;
    influence.Uninitialize();
    end.removed = {};
    roster.manager.unit_start = nullptr;
    if (auto* binding = messages.effects.notifications.at(player.id)) binding->decisions.unit_start = nullptr;
    grants.experience = {};
    grants.operation_definitions = nullptr;
    game.operations = nullptr;
    game.commands = nullptr;
    commands.Uninitialize();
}

const mv::Plot& HotseatScouts::World::tile(PlotCoord pos) {
    const auto index = grid.GetPlotIndex(pos);
    const auto& source = build.yields.plots.at(index);
    const auto& attributes = build.game.plots.at(index);
    auto& plot = plots.at(index);
    plot.location = pos;
    plot.terrain = source.terrain;
    plot.terrain_cost = source.terrain == 1 ? 1 : 2;
    plot.owner = source.owner;
    plot.district_type = source.GetDistrictType();
    plot.district_complete = source.IsDistrictComplete();
    // The capital centers are the scenario's only district rows.
    plot.city = attributes.city || plot.district_type != -1;
    plot.improvement = source.GetImprovementType();
    plot.improvement_owner = attributes.GetImprovementOwner();
    plot.improvement_pillaged = source.IsImprovementPillaged();
    plot.influence = influence.GetInfluence(index);
    plot.city_owner = plot.city ? source.owner : -1;
    plot.has_city_attributes = plot.city || attributes.HasCityAttributes();
    plot.city_domain_valid = plot.city;
    plot.city_domains = plot.city ? mv::Plot::GetDomainMask(2) : attributes.valid_domains;
    plot.water = source.IsWater(build.yields.defs);
    plot.impassable = source.impassable;
    return plot;
}

HotseatScouts::World::Actor::Actor(World& w, Unit& unit)
    : unit(unit), owner(w.roster.grants.movement), moving(owner.units.at(unit.id)),
      group(owner.formations.at(*moving.formation)),
      context{unit.owner, unit.id, -1, -1, 0, -1, -1, false, true, false, false, false, true, false, 0, 1},
      formation{group, group.GetLocation(), [this](Hash id) { return id == this->unit.id ? &manager : nullptr; }},
      placement{w.grid, group, owner.units, unit.owner, unit.layer},
      services{owner, w.roster}, manager{moving, unit.operations, &group.cache, context, w, &formation, &services},
      turn{moving, unit.health, unit.operations, {}, nullptr, unit.GetLocation(), unit.type, -1, true} {
    w.handlers.Bind(context);
    context.map = &w.grid;
    context.disabled_operations = &*unit.disabled_operations;
    const auto& sight = w.game.visibility->GetVisibility(unit.owner);
    context.visible_to_owner = [&sight](const auto& tile) { return sight.IsVisible(tile.index); };
    context.visible_to_any_human = [&w](PlotCoord pos) {
        for (auto id : w.game.lists.majors)
            if (w.game.IsHuman(id) && w.game.visibility->GetVisibility(id).IsVisible(pos)) return true;
        return false;
    };
    context.adjacent_cost = [this](const auto& plot) -> std::optional<Id> {
        if (placement.IsValidLocation(moving, plot.location, 0) != 1) return {};
        return placement.plot(plot.location).GetMovementCost(costs.city_cost);
    };
    placement.players = w.shared.players;
    placement.definitions = w.shared.definitions;
    placement.visible = w.shared.visible;
    paths.Initialize(w.grid);
    services.finder = paths.finders.front().get();
    services.BindPlacement(placement);
    services.ordinary.grants = &w.grants;
    services.ordinary.report_move = [this, &w](auto&, PlotCoord) {
        turn.location = this->unit.GetLocation();
        w.end.views.at(this->unit.id).location = turn.location;
    };
    services.children = [](auto&) { return std::vector<ops::Child>{}; };
    services.tutorial = [](auto&, PlotCoord) { return 0; };
    auto& q = services.finder->path.queries;
    q.edge = services.edge = [this](PlotCoord from, PlotCoord to) {
        const auto& dest = placement.plot(to);
        return GameCore::Rules::Movement::Instance{costs, services.finder->path.grid, placement.plot(from), dest,
            group.GetIgnores(owner.units, dest.terrain, -1), group.can_embark, false, false, {}, &group};
    };
    q.is_automated = [&unit](Hash) { return unit.operations.IsAutomated(); };
    q.influence = [&w](PlotCoord pos) { return w.influence.GetInfluence(pos); };
    q.revealed = [&sight](PlotCoord pos) { return sight.IsRevealed(pos); };
    q.adjacent_nonrevealed = [&sight](PlotCoord pos) { return sight.GetAdjacentNonRevealedCount(pos); };
    q.feature = [](PlotCoord) { return std::nullopt; };
    q.canyon = q.hills = [](PlotCoord) { return false; };
    w.start.actors.emplace(unit.id, UnitStartActor{turn, manager});
}

GameCore::Unit::Operations::Manager& HotseatScouts::World::operations(Unit& unit) {
    auto& actor = actors.at(unit.id);
    auto& context = actor.context;
    auto& turns = messages.turns;
    context.turn = turns.turn;
    context.turn_active = turns.players.at(unit.owner).IsTurnActive();
    context.local_player = turns.local_player;
    context.automation_player = turns.GetPlayerProcessingAutomation();
    context.tactical_commands = turns.IsAllowTacticalCommands(unit.owner);
    return actor.manager;
}

HotseatScouts::HotseatScouts(GameCore::Context::Instance& context, GameCore::Exports::Context& messages,
                             GameCore::Map::IInstance& grid, GameCore::Map::Improvement::Builder& build,
                             BarbarianUnitEnd& end)
    : world(std::make_unique<World>(context, messages, grid, build, end)) {}
HotseatScouts::~HotseatScouts() = default;
void HotseatScouts::initialize() { world->initialize(); }

} // namespace Simulation
