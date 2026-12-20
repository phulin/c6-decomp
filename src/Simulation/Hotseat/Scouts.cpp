#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "Simulation/Hotseat/Scouts.hpp"
#include "Simulation/TurnEffects.hpp"
#include "Simulation/BarbarianUnitEnd.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/AllowedMoveCollectionBuilder.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
#include "GameCore/Definition/UnitPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Rules/Movement/Definitions.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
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
using PlacementRules = GameCore::Rules::Players::Shared::Instance;
using Hash = std::uint32_t;
using Id = std::int32_t;
constexpr mv::Parameters costs{1, 2, 2, 2};

// Base leaders.xml, tactics.xml, units.xml and yields.xml, restricted to this scenario's one AI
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
            INSERT INTO AiLists VALUES ('Default Barbarian','TRAIT_LEADER_BARBARIAN','Tactics',NULL,NULL,NULL);
            INSERT INTO AiLists VALUES ('Default Barbarian HL','TRAIT_LEADER_BARBARIAN','Homeland',NULL,NULL,NULL);
            INSERT INTO AiFavoredItems(ListType,Item) VALUES
                ('Default Barbarian','Barbarian Rampage'), ('Default Barbarian','Attack High Priority'),
                ('Default Barbarian','Defend Camps'), ('Default Barbarian','Attack Civilians'),
                ('Default Barbarian','Plunder Trader'), ('Default Barbarian','Coastal Raid'),
                ('Default Barbarian','Pillage District'), ('Default Barbarian','Pillage Improvement'),
                ('Default Barbarian','Attack Medium Priority'), ('Default Barbarian','Move to Safety'),
                ('Default Barbarian','Attack Low Priority'), ('Default Barbarian','Chase Target'),
                ('Default Barbarian','Wander Near Camp'),
                ('Default Barbarian HL','Plunder Trader'), ('Default Barbarian HL','Move to Safety'),
                ('Default Barbarian HL','Explore Land'), ('Default Barbarian HL','End Turn');
            INSERT INTO AllowedMoves VALUES ('Move to Safety',1,1,1), ('Explore Land',2,1,0),
                ('End Turn',3,1,0), ('Attack High Priority',4,0,1), ('Attack Medium Priority',5,0,1),
                ('Attack Low Priority',6,0,1), ('Attack Civilians',7,1,1), ('Defend Camps',8,0,1),
                ('Chase Target',11,0,1), ('Pillage Improvement',13,0,1), ('Pillage District',14,0,1),
                ('Wander Near Camp',19,0,1), ('Coastal Raid',22,0,1), ('Plunder Trader',23,1,1),
                ('Barbarian Rampage',32,0,1);

            -- Base/assets/gameplay/data/units.xml, camp unit production costs.
            CREATE TABLE Units(UnitType, PseudoYieldType, Cost);
            INSERT INTO Units VALUES ('UNIT_SPEARMAN',NULL,65), ('UNIT_SCOUT','PSEUDOYIELD_UNIT_EXPLORER',30),
                ('UNIT_WARRIOR',NULL,40), ('UNIT_SLINGER',NULL,35);
            CREATE TABLE PseudoYields(PseudoYieldType, DefaultValue);
            INSERT INTO PseudoYields VALUES ('PSEUDOYIELD_UNIT_EXPLORER',1.0);
            CREATE TABLE UnitAiTypes(AiType, Priority, TypeValue);
            INSERT INTO UnitAiTypes VALUES ('UNITAI_SETTLE',NULL,0), ('UNITAI_BUILD',NULL,1),
                ('UNITAI_EXPLORE',NULL,2), ('UNITAI_COMBAT',NULL,3), ('UNITAI_DEFENDER',NULL,4);
            CREATE TABLE UnitAiInfos(UnitType, AiType);
            INSERT INTO UnitAiInfos VALUES ('UNIT_SCOUT','UNITAI_EXPLORE'), ('UNIT_WARRIOR','UNITAI_COMBAT'),
                ('UNIT_WARRIOR','UNITAI_EXPLORE'), ('UNIT_SPEARMAN','UNITAI_COMBAT'),
                ('UNIT_SPEARMAN','UNITAI_EXPLORE'), ('UNIT_SLINGER','UNITAI_COMBAT');
        )", nullptr, nullptr, nullptr)) throw std::runtime_error("cannot load barbarian move definitions");

        auto& leaders = const_cast<LeaderCollection&>(GetLeaderDefinitions());
        auto leader = std::make_unique<Leader>();
        leader->SetCollectionIndex(0);
        leader->SetLeaderType("LEADER_BARBARIAN");
        leader->SetIsIsBarbarianLeader(true);
        leaders.push_back(std::move(leader));
        auto& moves = const_cast<AllowedMoveCollection&>(GetAllowedMoveDefinitions());
        auto connection = std::make_unique<Database::SQLiteConnection>(db.get());
        DefinitionCollectionBuilder builder(connection.get());
        builder.BuildCollection<AllowedMoveCollectionBuilder>(moves);
        auto& roles = const_cast<UnitAiTypeCollection&>(GetUnitAiTypeDefinitions());
        auto& infos = const_cast<UnitAiInfoCollection&>(GetUnitAiInfoDefinitions());
        auto& yields = const_cast<PseudoYieldCollection&>(GetPseudoYieldDefinitions());
        builder.BuildCollection<UnitAiTypeCollectionBuilder>(roles);
        builder.BuildCollection<UnitAiInfoCollectionBuilder>(infos);
        builder.BuildCollection<PseudoYieldCollectionBuilder>(yields);
        UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(connection.get(), infos, roles);
        auto& types = const_cast<TargetTypeCollection&>(GetTargetTypeDefinitions());
        for (auto name : {"TARGET_CIVILIAN_UNIT", "TARGET_RELIGIOUS_CIVILIAN", "TARGET_TRADER", "TARGET_LOW_PRIORITY_UNIT",
                          "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT", "TARGET_BARBARIAN_CAMP",
                          "TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_ENEMY_PASSIVE_DISTRICT", "TARGET_NEUTRAL_CITY",
                          "TARGET_FRIENDLY_CITY", "TARGET_ALLY_SUPPORT", "TARGET_ENEMY_IMPROVEMENT", "TARGET_GOODY_HUT",
                          "TARGET_AIR_UNIT", "TARGET_NEUTRAL_CIVILIAN_UNIT"}) {
            auto target = std::make_unique<TargetType>();
            target->SetTargetType(name);
            target->SetCollectionIndex(types.GetCount());
            types.push_back(std::move(target));
        }
        auto& units = const_cast<UnitCollection&>(GetUnitDefinitions());
        std::unique_ptr<Database::IDatabaseQuery1> query(connection->Query(
            "SELECT rowid, PseudoYieldType, Cost FROM Units WHERE UnitType = ?", -1));
        if (!query) throw std::runtime_error("cannot read camp unit roles");
        for (const auto& row : barbarian.definitions) {
            query->Bind(1, row.name.c_str(), true);
            if (!query->Step()) throw std::logic_error("missing camp unit role row");
            auto unit = std::make_unique<GameCore::Definition::Unit>();
            unit->SetDatabaseRowId(query->GetInt(0));
            unit->SetPseudoYieldType(query->GetText(1));
            unit->SetCost(query->GetInt(2));
            query->Reset();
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
        UnitAiInfoCollectionPropertyBuilder::ResolveReferences(connection.get(), units, infos);
        UnitPseudoYieldReferencePropertyBuilder::ResolveReferences(connection.get(), units, yields);
        context.m_pGameplayDatabase = std::move(connection);
    }

    ~Catalog() { context.m_pGameplayDatabase.reset(); }
};
} // namespace

struct HotseatScouts::World final : ops::Effects {
    Catalog catalog;
    GameCore::Exports::Context& messages;
    GameCore::Map::Instance& map;
    GameCore::Map::IInstance& grid = map.grid;
    DistrictConstruction::World& sites;
    GameCore::Map::Improvement::Builder& build = sites.terrain.builder;
    BarbarianUnitEnd& end;
    Initialization::StartingGrants& grants = build.game.grants;
    Initialization::Initializer& game = grants.game;
    GameCore::Player::Instance& player = game.players.at(end.player.id);
    CityTransfer::Roster& roster = *player.roster;
    AI::Control::Manager& control = player.GetAiControlManager();
    ResourceClimate climate;
    GameCore::Game::Climate::Manager atmosphere{climate, &build.yields};
    RandomEvents::Manager events{atmosphere};
    Simulation::Weather::Context weather{events};
    GameCore::Map::Terrain::Manager terrainManager{&grid};
    std::map<Id, GameCore::Player::Diplomacy> participants;
    GameCore::Game::DiplomaticRelations diplomacy{64};
    GameCore::Formation::Instance empty;
    PlacementRules shared{grid, empty, roster.grants.movement.units, player.id, 0};
    // The scenario has no district bonuses to city strength.
    const std::vector<Id> city_strength = std::vector<Id>(sites.definitions.size());
    CityRangeAttack::DistrictStrength strength{grants, shared, {}, city_strength};
    AI::InfluenceMap influence;
    AI::GrandStrategic strategy;
    AI::Targets targets;
    GameCore::Player::Instance& freeCities = game.players.at(62);
    AI::InfluenceMap freeInfluence;
    AI::Targets freeTargets;
    AI::Planning::Manager planning;
    AI::Homeland homeland;
    AI::Tactical tactical;
    std::vector<mv::Plot> plots;
    GameCore::Formation::Movement pool{{false, true}};
    InfluenceSearch influenceSearch{pool, shared, costs};
    UnitStart start;
    RestRepair::Rules rest{start};
    UnitPillage::World pillage{build, end};
    ImprovementEntry::Rules entry{build, diplomacy, end};
    CoastalRaid::Capture capture{end.lifetime, end, *this};
    CoastalRaid::World coastal{pillage, entry, capture};
    UnitOperations::Worlds worlds{.rest = &rest, .pillage = &pillage, .coastal_raid = &coastal};
    UnitOperations::Definitions rows{{{ops::move_to_hash}, {ops::skip_hash}, {Fortify::fortify_hash},
        {GameCore::Unit::Operations::Pillage::GetOperationHash()},
        {GameCore::Unit::Operations::CoastalRaid::GetOperationHash()}}};
    UnitOperations::Registry handlers{rows};
    FormationCommands::State state{end.lifetime, {}, [this](Unit& unit) -> auto& { return operations(unit); }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;

    struct Experience {
        PlayerPromotions promotions;
        bool ready = false, notify = false;
        GameCore::Unit::Experience state;
        Experience(Unit& unit, GameCore::Random& random)
            : promotions{random, 5, {}, {}}, state(GameCore::Unit::Experience::Create(unit, promotions, ready, notify)) {}
    };
    std::map<std::pair<Id, Hash>, Experience> experience;

    struct Actor {
        Unit& unit;
        mv::Player& owner;
        mv::Unit& moving;
        GameCore::Formation::Instance& group;
        ops::Context context;
        ops::FormationState formation;
        PlacementRules placement;
        GameCore::Formation::Movement paths{{false, true}};
        ops::MoveServices services;
        GameCore::Unit::Operations::Manager manager;
        TurnUnit turn;
        Actor(World&, Unit&);
    };
    std::map<Hash, Actor> actors;

    World(GameCore::Context::Instance&, GameCore::Exports::Context&, GameCore::Map::Instance&,
          DistrictConstruction::World&, BarbarianUnitEnd&);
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
                           GameCore::Map::Instance& map, DistrictConstruction::World& sites,
                           BarbarianUnitEnd& end)
    : catalog(context, end.player), messages(messages), map(map), sites(sites), end(end), plots(grid.GetPlotCount()) {
    game.map_instance = &map;
    atmosphere.Initialize(&weather);
    atmosphere.BindTerrain(terrainManager);
    map.terrain_manager = &terrainManager;
    auto* area = map.EditAreas().Add();
    area->plots = grid.GetPlotCount();
    auto* region = map.EditRegions().Add();
    region->ChangePlotCount(grid.GetPlotCount());
    region->SetArea(area->GetID());
    map.GetRegionBuilder().owners.assign(grid.GetPlotCount(), region);
    pool.Initialize(grid);

    // Set the scenario's initial wars. No declaration event or treaty takes place.
    for (auto id : game.lists.alive) {
        if (id != player.id) diplomacy.war_types.at(diplomacy.index(player.id, id)) = 0;
        auto& owner = game.players.at(id);
        auto& participant = participants[id];
        participant.player = id;
        diplomacy.players.at(id) = &participant;
        auto& view = pillage.players[id];
        view.live = &owner;
        view.stats = entry.stats.at(id) = owner.EditStats();
        auto& slot = shared.players[id];
        slot.player = &grants.players.at(id).movement;
        slot.valid = slot.alive = slot.visibility = slot.enforces_borders = true;
        slot.team = game.GetTeam(id);
        slot.blocked_entry.resize(grants.types.size());
    }
    shared.relations = diplomacy;
    shared.plot = [this](PlotCoord p) -> const auto& { return tile(p); };
    AI::Planning::Instance::bindUnits(grants, shared);
    for (unsigned i = 0; i < grants.types.size(); ++i)
        shared.definitions[i] = {end.player.definitions.at(i).name, GameCore::Utilities::MakeHash("DOMAIN_LAND"),
                                 grants.types[i].formation_class};
    shared.visible = [this](Id id, PlotCoord pos) { return game.visibility->GetVisibility(id).IsVisible(pos); };
    const auto& parameters = *GameCore::Context::Globals::GetParameters();
    pillage.movement_cost = parameters.PILLAGE_MOVEMENT_COST();
    pillage.advanced_cost = parameters.PILLAGE_ADVANCED_MOVEMENT_COST();
    coastal.advanced_cost = parameters.COASTAL_RAID_ADVANCED_MOVEMENT_COST();
    pillage.at_war = [this](Id a, Id b) { return diplomacy.IsAtWar(a, b); };
    // Base improvements.xml, in the order of the scenario's improvement rows.
    pillage.improvements[0] = {GameCore::Utilities::MakeHash("PLUNDER_HEAL"), 50};
    pillage.improvements[1] = {GameCore::Utilities::MakeHash("PLUNDER_GOLD"), 50};
    capture.operations = state.operations;
    handlers.Initialize();
    commands.worlds.formation = &state;
    commands.Initialize();
    auto& components = *GameCore::Context::Globals::GetGame()->components;
    using Upgrades = GameCore::Unit::Upgrade::Manager;
    Upgrades::RegisterComponent(components, "UnitUpgrade", [this] {
        return new Upgrades(this->end.lifetime, climate, this->end, *this,
            [this](Unit& unit) -> auto& { return grants.GetExperience(unit); });
    });
}

void HotseatScouts::World::initialize() {
    if (!player.player_signals) player.player_signals = std::make_unique<GameCore::Player::Signals>();
    if (game.config.participants.empty()) game.config.participants = game.lists.ever_alive;
    game.commands = &commands;
    game.operations = &handlers;
    game.operation_worlds = &worlds;
    grants.operation_definitions = &rows;
    game.GetSignals().pillage = sites.terrain.pillage = &pillage;
    // InitializeComponents (0x2d77d80) installs the base handlers, then
    // replaces CoastalRaid and Pillage before any unit binds its context.
    game.InitializeComponents();
    for (unsigned i = 0; i < rows.size(); ++i)
        if (!handlers.GetHandler(i)) throw std::logic_error("missing camp unit operation");
    grants.experience = [this](Unit& unit) -> auto& {
        return experience.try_emplace(std::pair{unit.owner, unit.id}, unit, game.gameplay).first->second.state;
    };
    // The behavior tree factory has already loaded against its scoped database.
    // Attach the shared registry after the operation pass to avoid reloading it.
    game.components = GameCore::Context::Globals::GetGame()->components;
    GameCore::Unit::Upgrade::Manager::Edit(*game.components)->Initialize(game.components);
    start.Bind(roster, messages.effects);
    end.removed = [this](Hash id) {
        start.actors.erase(id);
        std::erase(control.units, &end.views.at(id));
        actors.erase(id);
        experience.erase({player.id, id});
        pillage.players.at(player.id).units.erase(id);
    };
    // Both NPCs observe the same map through their own visibility and knowledge.
    const auto bindTargets = [&](GameCore::Player::Instance& owner, AI::InfluenceMap& cells, AI::Targets& list) {
        cells.Initialize(&owner);
        cells.bindGeneration(sites, diplomacy, &strength, &capture, &influenceSearch);
        owner.influence_map = &cells;
        owner.EditDistricts()->sites = &sites;
        owner.GetCityManager()->district_strength = &strength;
        list.relations = &diplomacy;
        owner.external_targets = &list;
    };
    bindTargets(freeCities, freeInfluence, freeTargets);
    freeCities.InitializeAiSystems();
    freeCities.GetCityManager()->district_relations = &diplomacy;
    bindTargets(player, influence, targets);
    strategy.bind(player);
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
    player.unit_planning = &planning;
    player.m_pkHomelandAI = &homeland;
    player.m_pkTacticalAI = &tactical;
    player.InitializeAiSystems();
    if (!homeland.IsInitialized() || !tactical.IsInitialized())
        throw std::logic_error("camp unit AI startup failed");
    if (!freeTargets.boundTo(freeCities) || !targets.boundTo(player))
        throw std::logic_error("missing NPC target services");
}

HotseatScouts::World::~World() {
    if (homeland.IsInitialized()) homeland.Uninitialize();
    if (tactical.IsInitialized()) tactical.Uninitialize();
    player.m_pkHomelandAI = nullptr;
    player.m_pkTacticalAI = nullptr;
    freeCities.GetCityManager()->district_relations = nullptr;
    for (auto* owner : {&freeCities, &player}) {
        if (auto* list = owner->EditTargets()) list->Uninitialize();
        owner->external_targets = nullptr;
        if (owner->influence_map) owner->influence_map->Uninitialize();
        owner->influence_map = nullptr;
        owner->GetCityManager()->district_strength = nullptr;
        owner->EditDistricts()->sites = nullptr;
    }
    if (freeCities.GetAiControlManager().IsInitialized()) freeCities.GetAiControlManager().Uninitialize();
    planning.Uninitialize();
    player.unit_planning = nullptr;
    player.grand_strategic_ai = nullptr;
    if (control.IsInitialized()) control.Uninitialize();
    end.removed = {};
    roster.manager.unit_start = nullptr;
    if (auto* binding = messages.effects.notifications.at(player.id)) binding->decisions.unit_start = nullptr;
    grants.experience = {};
    grants.operation_definitions = nullptr;
    map.terrain_manager = nullptr;
    game.map_instance = nullptr;
    game.GetSignals().pillage = sites.terrain.pillage = nullptr;
    game.operation_worlds = nullptr;
    game.operations = nullptr;
    game.commands = nullptr;
    game.components = nullptr;
    commands.Uninitialize();
    start.actors.clear();
    actors.clear();
    for (auto& unit : roster.grants.units.Native()) unit.disabled_operations.reset();
    handlers.Uninitialize();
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
    plot.city = attributes.city;
    plot.improvement = source.GetImprovementType();
    plot.improvement_owner = attributes.GetImprovementOwner();
    plot.improvement_pillaged = source.IsImprovementPillaged();
    plot.influence = influence.GetInfluence(index);
    plot.city_owner = plot.city ? source.owner : -1;
    plot.has_city_attributes = attributes.HasCityAttributes();
    plot.city_domain_valid = plot.city;
    plot.city_domains = attributes.valid_domains;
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
    w.pillage.players.at(unit.owner).units.try_emplace(unit.id);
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
    if (&actor.unit != &unit) throw std::logic_error("camp operation requires the live barbarian unit");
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
                             GameCore::Map::Instance& map, DistrictConstruction::World& sites,
                             BarbarianUnitEnd& end)
    : world(std::make_unique<World>(context, messages, map, sites, end)) {}
HotseatScouts::~HotseatScouts() = default;
void HotseatScouts::initialize() { world->initialize(); }

} // namespace Simulation
