#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include <type_traits>
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "Serialization/GameLinkedStream.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Definition/Terrain.hpp"

#include <sstream>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::UnitLifetime;
namespace init = Simulation::Initialization;
using init::Hash;
using FoundCity::Step;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

constexpr PlotCoord center{7, 6};
constexpr Hash first = 65536, second = 131073, third = 196610;

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, Combat::HealthEffects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{16, 14, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules rules;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, rules, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Unit::Manager manager{cities};
    std::vector<Simulation::Movement::Event> events{};
    std::vector<Hash> deaths{};
    Id damage_events = 0;

    Fixture() {
        config.slots[0].status = 3;
        grants.types.resize(2);
        grants.types[0].base_moves = 2;
        grants.types[0].combat = 20;
        grants.types[1].layer = 1;
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
        cities.plots.resize(map.GetPlotCount());
        cities.dispatch = [&](Step step, auto*, GameCore::Unit::Instance* unit, Id) {
            if (step == Step::delayed_death) {
                check(unit->operations.IsDelayedDeath() && unit->health.delayed_death &&
                      unit->GetTrade().delayed_death, "flags before signal");
                deaths.push_back(unit->id);
            }
        };
        gameplay.Initialize(34);
    }

    GameCore::Unit::Instance& add(Id owner, PlotCoord location = center, Id type = 0) {
        auto* unit = grants.Create(owner, type);
        if (location.IsValid()) grants.Set(*unit, location, false);
        return *unit;
    }

    void Send(Simulation::Movement::Event event) override { events.push_back(event); }
    void Kill(Combat::MeleeUnit& u, bool delay, Id player) override { manager.Kill(u, delay, player); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override { ++damage_events; }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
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

void test_component() {
    static_assert(std::is_abstract_v<GameCore::Unit::IManager> && std::is_abstract_v<GameCore::Unit::CManager>);
    static_assert(std::is_base_of_v<GameCore::Unit::CManager, GameCore::Unit::Manager>);
    Fixture f;
    Components::Context context;
    GameCore::XP2::Game::Instance xp2(context, [](auto, auto) { return Components::Factory{}; });
    xp2.RegisterComponents();
    check(xp2.unit_manager_index == 0 && xp2.unit_manager_hash == GameCore::Utilities::MakeHash("UnitManager") &&
          xp2.m_kComponentRegistry.at(xp2.unit_manager_index).m_uiID == xp2.unit_manager_hash,
          "XP2 registration records the unit factory");
    Components::Game game(context, {});
    check(!GameCore::Unit::Manager::Get(game) && !GameCore::Unit::Manager::Edit(game) && !f.manager.parent, "no registered manager");
    game.RegisterComponent("Other", {});
    GameCore::Unit::Manager::RegisterComponent(game, "UnitManager", [&] { return GameCore::Unit::Manager::CreateComponent(f.cities).release(); });
    check(game.unit_manager_index == 1 && game.unit_manager_hash == GameCore::Utilities::MakeHash("UnitManager") &&
          !GameCore::Unit::Manager::Get(game), "register captures hash and actual component index");
    auto created = GameCore::Unit::Manager::CreateComponent(f.cities);
    check(created && !created->parent && &created->world == &f.cities, "factory binds world");
    game.AddComponent(nullptr, "Other");
    game.AddComponent(game.m_kComponentRegistry[1].m_kCreator(), "UnitManager");
    auto* manager = GameCore::Unit::Manager::Edit(game);
    check(manager && GameCore::Unit::Manager::Get(game) == manager, "both lookups resolve the same object");
    manager->Initialize(&game);
    manager->Uninitialize();
    check(manager->parent == &game, "uninitialization leaves the parent attached");
    manager->Reset();
    check(manager->parent == &game, "reset uses the saved parent");
    f.game.components = &game;
    created->Initialize(f.game.components);
    check(created->parent == &game, "factory receiver binds active game");

    auto& unit = f.add(0);
    auto& roster = f.grants.players.at(0).movement;
    auto& moving = roster.units.at(first);
    auto& group = roster.formations.at(first);
    f.events.clear();
    manager->ChangeMovesRemaining(unit, -1);
    check(moving.remaining_q8 == 256 && group.remaining_q8 == 256 && f.events.size() == 2,
          "whole movement change reaches unit and formation");
    manager->ChangeMovesRemaining(unit, 1 << 24);
    check(moving.remaining_q8 == 256 && f.events.size() == 2, "Q8 conversion wraps before dispatch");
    moving.needs_attention = true;
    manager->FinishMoves(unit);
    check(!moving.remaining_q8 && !moving.needs_attention && !group.remaining_q8 && f.events.size() == 5 &&
          f.events[3].type == Simulation::Movement::EventType::unit_exhausted && !f.gameplay.calls,
          "finish dispatch reports exhaustion before group synchronization");
    manager->FinishMoves(unit);
    check(f.events.size() == 5, "finishing an exhausted unit is silent");
}

void test_formations() {
    static_assert(!std::is_move_constructible_v<init::GrantPlayer>);
    static_assert(!std::is_copy_constructible_v<init::GrantPlayer>);
    Fixture f;
    f.processor.players[0].valid = true;
    f.grants.types[0].formation_class = 0x9ad485f8;
    f.grants.types[1].formation_class = 0xc2510aa7;
    f.grants.types[1].trader = true;
    auto& one = f.add(0);
    auto& two = f.add(0, {6, 6}, 1);
    auto& player = f.grants.players.at(0);
    auto& groups = player.movement.formations;
    auto& group = groups.at(first);
    check(group.GetOwner() == 0 && group.GetID() == first && group.GetLocation() == center &&
          group.GetComponentID() == Component{PlayerTypes(0), first, ComponentID::FORMATION} &&
          group.GetAutoArchive().GetID() == group.GetComponentID().GetBits() &&
          &group.GetUnits() == &group.members && group.GetUnits() == std::vector{first},
          "creation attaches the archive ID after adding the member");
    check(&two.GetTrade() == &two.trade && two.GetTrade().key == Trade::UnitID{0, second} &&
          two.GetTrade().trader && !one.GetTrade().trader &&
          two.GetTrade().plot == f.map.GetPlotIndex({6, 6}), "unit owns its trade component");
    group.members.push_back(second);
    auto& mover = player.movement.units.at(second);
    mover.can_embark = true;
    mover.ranged_combat = 10;
    check(!group.CanEmbark() && !group.IncludesRangedCombatUnits(), "cached flags before refresh");
    player.movement.UpdateAttributes(first, f);
    check(group.CanEmbark() && group.IncludesRangedCombatUnits() &&
          group.IncludesUnitOfClass(f.grants, 2) && !group.IncludesUnitOfClass(f.grants, 4),
          "class scan and cached ranged and embark flags");
    one.barbarian_tribe = 3;
    two.barbarian_tribe = 7;
    check(group.GetBarbarianTribeIndex(f.grants) == -1, "ordinary member's tribe ignored");
    f.config.slots[0].level = init::barbarian;
    check(group.GetBarbarianTribeIndex(f.grants) == 3, "first barbarian wins");
    one.barbarian_tribe = -1;
    check(group.GetBarbarianTribeIndex(f.grants) == -1, "negative first tribe still terminates search");
    group.members.insert(group.members.begin(), third);
    mover.religious_strength = -1;
    check(!group.IncludesReligiousCombatUnits(f.grants), "missing and nonpositive members skipped");
    mover.religious_strength = 1;
    check(group.IncludesReligiousCombatUnits(f.grants), "live positive religious strength");

    GameCore::Player::Formations list(3);
    check(list.owner == 3 && list.Begin() == list.End(), "new empty collection");
    auto* high = list.CreateAt(0x10006);
    check(high && high->GetID() == UINT32_MAX && high->GetOwner() == 0 && high->GetDomain() == 0 &&
          high->GetUnits().empty() && !high->GetLocation().IsValid() && !high->GetAutoArchive().GetID(),
          "sparse slot constructs defaults before archive data");
    high->id = 0x10006;
    high->domain = 2;
    high->members = {1, 2};
    high->includes_ranged = high->ignores_zoc = high->can_capture = true;
    high->has_moved = high->moved_into_zoc = high->evaluating = true;
    high->can_embark = high->embarked = high->can_attack = true;
    high->remaining_q8 = 128;
    high->location = center;
    high->Initialize(3);
    check(high->GetOwner() == 3 && high->GetID() == 0x10006 && high->GetUnits().empty() &&
          !high->GetLocation().IsValid() && !high->remaining_q8 && !high->HasMoved() &&
          !high->HasMovedIntoZOC() && !high->evaluating && !high->CanAttack() &&
          !high->CanEmbark() && !high->IsEmbarked() && high->IncludesRangedCombatUnits() &&
          high->IgnoresZOC() && high->CanCapture() && high->GetDomain() == 2,
          "initialize clears only the six flags written by XP2");
    list.Initialize(5);
    auto* low = list.CreateAt(0x30000);
    check(list.owner == 5 && list.size() == 2 && &*list.Begin() == low &&
          &*++list.Begin() == high && list.Find(6) == high &&
          list.CreateAt(0xabcd0006) == high && !list.Find(4) && !list.Find(UINT32_MAX),
          "rebinding retains entries, low-word lookup and slot traversal");
    check(list.EditList().NextID() == 0x10001, "sparse gaps kept ahead of fresh slots");
    list.Reset();
    check(list.owner == 5 && list.empty() && !list.GetList().Generation() && list.GetList().Capacity() == 8 &&
          list.GetList().FreeIndices().size() == 8 && list.GetList().FirstFree() == 0,
          "reset clears slots while retaining parent");
    list.CreateAt(1);
    list.Uninitialize();
    check(list.owner == 5 && list.Begin() == list.End(), "uninitialize delegates to reset");
}

void test_formation_lifetime() {
    struct Trace final : ArchiveSync {
        const void* fields[17]{};
        unsigned registered = 0, released = 0;
        bool detached = false, valid = true;
        const Simulation::Movement::Unit* moving = nullptr;
        const GameCore::Unit::Instance* member = nullptr;

        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            if (registered < 17) fields[registered] = field.value;
            ++registered;
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (!released) {
                valid &= field.name == "m_kUnitIDList" && field.dirty;
                if (moving) valid &= !moving->formation && !member->unresolved_formation;
            }
            valid &= released < 17 && fields[16 - released] == field.value;
            ++released;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            detached = archive.variables.empty() && released == 17;
        }
    } trace;
    {
        GameCore::Formation::Instance group(&trace);
        check(trace.registered == 17 && trace.fields[0] == &group.id &&
              trace.fields[14] == &group.cache && trace.fields[15] == &group.cache.location &&
              trace.fields[16] == &group.members && !group.GetAutoArchive().getHeader().m_priority,
              "formation archive registers live fields in order");
    }
    check(trace.valid && trace.detached, "formation releases fields in reverse order before archive detach");

    Trace live;
    {
        Fixture f;
        auto& unit = f.add(0);
        auto& roster = f.grants.State(0);
        auto& group = roster.movement.formations.at(first);
        auto& archive = group.GetAutoArchive();
        for (const auto& field : archive.variables) live.Register(archive, field);
        live.moving = &roster.movement.units.at(first);
        live.member = &unit;
        unit.unresolved_formation = first + 0x30000;
        archive.sync = &live;
    }
    check(live.valid && live.detached, "player destruction clears both unit links before archive release");
}

void test_formation_delta() {
    Fixture f;
    auto& roster = f.grants.State(0);
    auto& u = *roster.CreateAt(second);
    auto& moving = roster.movement.units.at(second);
    moving.remaining_q8 = 120;
    auto& group = *roster.movement.formations.CreateAt(first);
    group.id = first;
    group.owner = 0;
    check(u.archive.formation_changed == init::OnFormationIDChanged, "delta callback installed");
    init::OnFormationIDChanged(u, f.grants, 0x80000000);
    check(moving.formation == first && group.members.empty() && !u.archive_id,
          "delta lookup repairs only the cached link by slot");
    u.archive.formation_changed(u, f.grants, 0x10008);
    check(!moving.formation && u.unresolved_formation == 0x10008, "missing delta keeps the wire ID");
    u.PostAutoArchiveCreate(f.grants);
    check(!moving.formation && !u.unresolved_formation, "archive post-create invalidates a missing ID");
    u.archive.formation_changed(u, f.grants, first);
    init::OnFormationIDChanged(u, f.grants, init::none);
    check(!moving.formation && !u.unresolved_formation && moving.remaining_q8 == 120 &&
          group.members.empty() && f.events.empty() && f.gameplay.GetSeed() == 34 &&
          !f.gameplay.calls && !f.map_random.calls, "invalid ID detaches without movement or RNG");
}

void test_archive_links() {
    Fixture f;
    auto& manager = f.manager;
    auto& roster = f.grants.State(0);
    auto* unit = roster.CreateAt(second);
    check(unit && roster.CreateAt(1) == unit && !unit->GetAutoArchive() && !roster.peak_units,
          "unit slot reserved without normal grants");
    auto& moving = roster.movement.units.at(second);
    moving.formation = first;
    unit->PostAutoArchiveCreate(f.grants);
    check(unit->GetAutoArchive() == Component{PlayerTypes(0), second, ComponentID::UNIT}.GetBits() && !moving.formation,
          "missing group invalidates imported link");
    auto* group = manager.CreateFormation({PlayerTypes(0), first, ComponentID::FORMATION}, [](GameCore::Formation::Instance& loaded) {
        loaded.id = first;
        loaded.owner = 0;
        loaded.location = center;
        loaded.members = {third, second};
        loaded.remaining_q8 = 317;
    });
    check(group && moving.formation == first && group->remaining_q8 == 317 &&
          group->GetAutoArchive().GetID() == Component{PlayerTypes(0), first, ComponentID::FORMATION}.GetBits(),
          "group restoration skips missing member without recomputing movement");
    moving.formation.reset();
    group->PostAutoArchiveCreate(f.grants);
    check(moving.formation == first, "group repair reaches an existing member");
    auto* added = manager.CreateUnit({PlayerTypes(0), third, ComponentID::UNIT}, [](GameCore::Unit::Instance& restored, Simulation::Movement::Unit& state) {
        check(restored.archive.priority == 1 && !restored.archive_id &&
              restored.archive.formation_changed && !state.attacks_remaining &&
              restored.operations.automation == 0, "archive path constructs before loading fields");
        restored.type = 1;
        state.formation = 0x550000;
        state.remaining_q8 = 258;
    });
    check(added && added->GetAutoArchive() == Component{PlayerTypes(0), third, ComponentID::UNIT}.GetBits() &&
          roster.movement.units.at(third).formation == first && !roster.peak_units && f.events.empty(),
          "unit restoration repairs a stale generation without normal initialization");
    int disconnected = 0;
    added->archaeology.unsubscribe_home = [&] {
        check(roster.FindByID(third) == added && roster.movement.units.contains(third),
              "manager releases while both views exist");
        ++disconnected;
    };
    check(!manager.DestroyUnit(Component{PlayerTypes(0), 77, ComponentID::UNIT}) && !disconnected && manager.DestroyUnit(Component{PlayerTypes(0), third, ComponentID::UNIT}) &&
          disconnected == 1 && !roster.FindByID(third) && group->GetUnits() == std::vector{second},
          "archive destruction uses the immediate kill path");
    group->members = {77, second + 0x40000};
    unit->unresolved_formation = first + 0x50000;
    {
        const auto snapshot = roster.movement;
        check(snapshot.formations.Find(first) != group, "movement copy owns its formation slots");
    }
    check(moving.formation == first && unit->unresolved_formation, "snapshot teardown leaves live links alone");
    check(manager.DestroyFormation({PlayerTypes(0), 0, ComponentID::FORMATION}) && !manager.DestroyFormation({PlayerTypes(0), first, ComponentID::FORMATION}) &&
          roster.movement.formations.empty() && !moving.formation && !unit->unresolved_formation &&
          !f.gameplay.calls, "group destruction finds the current unit generation and clears both links");
}

void test_path_projection() {
    GameCore::Unit::MovementNode source;
    source.result = GameCore::Pathfinder::ResultNode{257, -2, 0x4142, 33, -4};
    source.exit_source = -123;
    source.entry_source = 456;
    const GameCore::Unit::MovementNode moved(std::move(source));
    check(moved.result.data1_q8 == 257 && moved.result.data2 == -2 && moved.result.flags == 0x4142 &&
          moved.result.x == 33 && moved.result.y == -4 && moved.exit_source == -123 && moved.entry_source == 456 &&
          source.exit_source == -123 && source.entry_source == 456, "node move keeps both signed sources");

    Fixture f;
    auto& unit = f.add(0);
    auto& moving = f.grants.players.at(0).movement.units.at(first);
    const Component key = GetComponentID(unit);
    const auto dest = f.map.GetPlotIndex({12, 6});
    const auto from = f.map.GetPlotIndex(center);
    GameCore::Map::Player::Visibility::Instance sight;
    sight.Initialize(nullptr, 0, 16, 14, true, false);
    std::vector<Terrain::Edges> edges(f.map.GetPlotCount());
    edges.at(from).river_count = 1;
    edges.at(from).river_crossings = 1 << f.map.GetDirectionToPlot(center, {8, 6});
    Routes::Area mountains;
    mountains.mountains = true;
    GameCore::Map::Route::Manager portals(f.map, {[&](const auto&) { return &mountains; }});
    portals.Initialize(f.map, [](auto) {});
    portals.AddPortalAtPlot({8, 6}, {9, 6});
    portals.AddPortalAtPlot({12, 6}, {11, 6});
    std::vector<Id> crossings{4};
    std::vector<GameCore::Unit::MovementNode> nodes(1);
    check(nodes[0].exit_source == -1 && nodes[0].entry_source == -1 &&
          nodes[0].result.GetLocation() == PlotCoord{-1, -1}, "empty movement node");
    nodes[0].Copy({123, 9, 3, 2, 5});
    check(nodes[0].result.GetLocation() == PlotCoord{2, 5} && nodes[0].result.data1_q8 == 123 &&
          nodes[0].result.data2 == 9 && nodes[0].result.flags == 3, "copy preserves result metadata");
    Hash observed = 0;
    Id result = -1;
    PathInputs inputs{sight, edges, portals, [&](GameCore::Pathfinder::ResultNodeArray* output, PlotCoord p, Hash flags) {
        check(p == PlotCoord{12, 6}, "destination forwarded");
        observed = flags;
        if (result != 2) output->path = {{0, 2, 1, 12, 6}, {8, 1, 0, 8, 6}, {250, 1, 0, 7, 6}};
        return result;
    }};
    check(!f.manager.GetMoveToPath(key, UINT32_MAX, nodes, crossings, inputs) && crossings.empty() &&
          nodes.size() == 1 && !observed, "invalid plot clears only obstacles");
    check(!f.manager.GetMoveToPath({PlayerTypes(0), second, ComponentID::UNIT}, dest, nodes, crossings, inputs) && nodes.empty() &&
          !observed, "missing unit clears nodes without testing movement");
    moving.can_attack = true;
    moving.attacks_remaining = 1;
    check(!f.manager.GetMoveToPath(key, dest, nodes, crossings, inputs) && nodes.empty() &&
          observed == 0x4010, "negative search result rejected with attack enabled");
    moving.attacks_remaining = 0;
    result = 2;
    check(f.manager.GetMoveToPath(key, dest, nodes, crossings, inputs) && nodes.empty() &&
          observed == 0x4000, "positive search may have no nodes");
    result = 1;
    check(f.manager.GetMoveToPath(key, dest, nodes, crossings, inputs) && nodes.size() == 3 &&
          crossings.empty() && nodes[1].exit_source == -1, "unrevealed obstacles suppressed");
    sight.SetGroupRevealed(Visibility::combined, from + 1, true);
    check(f.manager.GetMoveToPath(key, dest, nodes, crossings, inputs) && crossings == std::vector{from} &&
          nodes[1].exit_source == from + 2 && nodes[0].entry_source == dest - 1 &&
          nodes[2].entry_source == -1 && nodes[0].result.flags == 1 && !f.gameplay.calls,
          "revealed far bank and nonadjacent portal sources follow reverse path storage");

    struct Preview : SkipTurn::Effects {
        std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
        void Send(Id, Hash, SkipTurn::Event) override { throw std::logic_error("unexpected order event"); }
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } preview;
    auto& player = f.grants.players.at(0).movement;
    SkipTurn::FormationState state{player.formations.at(*moving.formation), center, {}};
    GameCore::Pathfinder::ResultNodeArray active;
    active.path = {{3, 4, 0, 1, 2}};
    SkipTurn::Context context{};
    context.unit_id = unit.id;
    context.player_human = true;
    context.plot_unit_limit = 1;
    context.map = &f.map;
    context.visible_to_owner = [](const auto&) { return true; };
    SkipTurn::MoveServices services{player, f};
    services.validate = [](const auto&, auto, auto, auto*, auto, auto) { return 1; };
    GameCore::Pathfinder::TwoLayer finder{{16, 14, true, false}, {false, true}};
    services.finder = &finder;
    auto& query = finder.path.queries;
    query.is_automated = [](auto) { return false; };
    query.visible = query.revealed = [](auto) { return true; };
    query.mountain = query.impassable = query.water = query.canyon = [](auto) { return false; };
    query.placement = [](auto, auto) { return 1; };
    query.friendly_count = [](auto p) { return unsigned(p == center); };
    query.occupants = [](auto) { return Simulation::Movement::PathOccupants{-1, {}, false, false}; };
    query.feature = [](auto) { return std::nullopt; };
    query.plot_owner = [](auto) { return -1; };
    query.edge = [](auto a, auto b) {
        GameCore::Rules::Movement::Instance step{{1, 2, 2, 2}, {16, 14, true, false}, {}, {}, {}, false, false, false, {}};
        step.from.location = a;
        step.to.location = b;
        step.to.terrain_cost = 1;
        return step;
    };
    query.renewal_zoc = query.slowed_by_zoc = [](auto, auto) { return false; };
    GameCore::Unit::Operations::Manager actor{moving, unit.operations, &active, context, preview, &state, &services};
    const SkipTurn::MoveExecution move(actor);
    inputs.test_move = [&](auto* output, auto p, auto flags) { return move.TestMoveTo(output, p, flags); };
    check(f.manager.GetMoveToPath(key, from + 1, nodes, crossings, inputs) && nodes.size() == 2 &&
          nodes[0].result.GetLocation() == PlotCoord{8, 6} && nodes[1].result.GetLocation() == center &&
          crossings == std::vector{from} && active.path.size() == 1 && active.path[0].data2 == 4 &&
          moving.remaining_q8 == 512 && state.location == center && !f.gameplay.calls,
          "live movement search leaves the operation path and formation unchanged");
}

void test_create_at_plot() {
    Fixture f;
    auto& player = f.grants.State(0);
    check(!f.manager.Create(0, 700, center.x, center.y) && !player.units.Slots().Generation() &&
          f.deaths.empty(), "unknown type never reaches placement or destruction");
    std::vector<Id> origins;
    f.grants.dispatch = [&](init::GrantStep step, Id, GameCore::Unit::Instance* unit, Id value) {
        if (step != init::GrantStep::game_unit) return;
        check(unit && !unit->operations.location.IsValid(), "creation precedes placement");
        origins.push_back(value);
    };
    f.grants.plot = [](const auto&, const auto& plot) {
        return init::PlacementPlot{.impassable = plot.location == center, .revealed = true};
    };
    check(!f.manager.Create(0, 0, center.x, center.y, 42) && player.units.empty() &&
          player.movement.units.empty() && player.movement.formations.empty() &&
          player.peak_units == 1 && f.grants.occupants.GetLayers().empty() &&
          f.deaths == std::vector<Hash>{first}, "failed placement destroys the freshly allocated unit");
    const auto* unit = f.manager.Create(0, 0, 8, 6);
    check(unit && unit->id == 0x20000 && unit->operations.location == PlotCoord{8, 6} &&
          player.movement.formations.at(0x20000).GetLocation() == PlotCoord{8, 6} &&
          f.grants.occupants.GetUnitCount(8, 6, 0) == 1 && f.deaths.size() == 1 &&
          origins == std::vector<Id>{42, -1} && !f.gameplay.calls,
          "success recycles both slots with new serials and preserves the city argument");

    f.gameplay.Initialize(591941);
    player.names = {{true, false}};
    player.name_manager->EditUsageCounts().assign(1, 0);
    f.grants.types[1].spy = true;
    check(!f.manager.Create(0, 1, 8, 7) && player.units.size() == 1 && player.peak_units == 2 &&
          player.name_manager->UsageCounts()[0] == 1 && f.gameplay.calls == 1 && f.gameplay.seed == 2931538842u &&
          !f.map_random.calls && f.deaths == std::vector<Hash>{first, 0x30001},
          "rejection on a non-district leaves the spy's citizen name draw consumed");
}

void test_pairings() {
    Pairings pairs;
    const Component a{PlayerTypes(0), first, ComponentID::UNIT}, b{PlayerTypes(1), first, ComponentID::UNIT}, c{PlayerTypes(0), first, ComponentID::CITY};
    std::vector<Pairings::Event> events;
    pairs.report = [&](auto event, auto parent, auto child) {
        events.push_back(event);
        check(pairs.GetParent(child) == (event == Pairings::Event::added ? parent : empty),
              "reverse mapping updated before report");
    };
    check(!pairs.AddChild(empty, b) && !pairs.AddChild(a, empty) &&
          !pairs.RemoveChild(empty, b) && !pairs.RemoveChild(a, empty) &&
          pairs.GetParent(empty) == empty && pairs.GetChildren(empty).empty() &&
          pairs.GetNumChildren(empty) == 0 && events.empty(), "empty components");
    check(pairs.AddChild(a, b) && !pairs.AddChild(a, b) && pairs.AddChild(a, c) &&
          pairs.GetNumChildren(a) == 2 && pairs.GetChildren(a) == std::vector{b, c} &&
          pairs.GetParent(b) == a && pairs.GetParent(c) == a, "type, player and insertion order");
    check(!pairs.MoveChild(a, b) && !pairs.RemoveChild(a, a) && !pairs.RemoveChild(b, c) &&
          pairs.MoveChild(c, b) && pairs.GetParent(b) == c &&
          pairs.GetChildren(a) == std::vector{c}, "move removes old link first");
    check(pairs.RemoveChild(a, c) && pairs.GetParent(c) == empty &&
          !pairs.MoveChild(empty, b) && pairs.GetParent(b) == empty &&
          pairs.GetNumChildren(c) == 0, "move to empty detaches even though add fails");
    using enum Pairings::Event;
    check(events == std::vector{added, added, removed, added, removed, removed}, "pair reports");
    check(pairs.AddChild(a, b) && pairs.AddChild(c, b) && pairs.GetParent(b) == c &&
          pairs.GetNumChildren(a) == 1 && pairs.RemoveChild(a, b) &&
          pairs.GetParent(b) == empty && pairs.GetNumChildren(c) == 1,
          "direct add to another parent leaves original forward link");
}

void test_promotions() {
    const Component a{PlayerTypes(0), first, ComponentID::UNIT}, b{PlayerTypes(0), second, ComponentID::UNIT}, c{PlayerTypes(1), first, ComponentID::UNIT};
    GameCore::Reporting::Notification::PromoteUnit notice{a, {a, a, b, c}};
    RemovePromotableUnit(notice, empty);
    RemovePromotableUnit(notice, {PlayerTypes(0), first, ComponentID::CITY});
    check(notice.units.size() == 4, "missing targets");
    RemovePromotableUnit(notice, a);
    check(notice.units == std::vector{b, c} && notice.target == b, "erase matches and retarget");
    RemovePromotableUnit(notice, c);
    RemovePromotableUnit(notice, b);
    check(notice.units.empty() && notice.target == b, "empty list keeps previous target");

    Fixture f;
    auto& unit = f.add(0);
    f.add(0, {8, 7});
    auto& opponent = f.add(1);
    const GameCore::Unit::Instance loaded{1, 2, third};
    check(GetComponentID(opponent) == c && GetComponentID(unit) == a &&
          loaded.health.owner == 1 && loaded.health.id == third, "component identity");
    notice = {a, {a, b}};
    Id lookups = 0;
    f.cities.find_promotion = [&](Id owner) {
        ++lookups;
        auto& p = f.grants.players.at(owner);
        check(owner == 0 && p.units.contains(first) && !p.movement.formations.contains(first),
              "lookup after formation teardown and before unit erase");
        return &notice;
    };
    f.cities.Destroy(&opponent);
    f.cities.DelayedDestroy(&unit);
    check(!lookups && notice.target == a, "AI and delayed destruction skip human lookup");
    f.cities.Destroy(&unit);
    check(lookups == 1 && notice.units == std::vector{b} && notice.target == b, "human promotion removal");
}

void test_registered_positions() {
    Fixture f;
    auto& grid = f.grants.occupants;
    auto& firstUnit = f.add(0);
    auto& secondUnit = f.add(1);
    const auto left = GetComponentID(firstUnit);
    const auto right = GetComponentID(secondUnit);
    const auto& stack = grid.GetUnits(center);
    const auto& read = grid;
    const auto* ground = read.FindLayer(0);
    check(ground && stack.size() == 2 && stack[0] == left && stack[1] == right &&
          f.manager.EditUnit(stack.front()) == &firstUnit && f.manager.EditUnit(stack.back()) == &secondUnit,
          "registration preserves both owners of the same serial");
    constexpr PlotCoord next{8, 6};
    check(f.grants.Set(firstUnit, next, false) && stack.size() == 1 && stack.front() == right &&
          grid.GetUnits(next).front() == left && firstUnit.GetLocationLayer(grid) == 0 &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 1 &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(next)) == 1, "move updates both live cells");
    check(f.grants.Set(firstUnit, center, false) && &stack == &grid.GetUnits(center) &&
          stack.front() == right && stack.back() == left && grid.GetUnits(next).empty(),
          "return appends behind the surviving unit");
    check(f.manager.Kill(&secondUnit, true, -1) && f.manager.EditUnit(right) == &secondUnit &&
          stack.size() == 1 && stack.front() == left && secondUnit.GetLocationLayer(grid) == -1 &&
          f.manager.DoDelayedDeath(secondUnit) && !f.manager.EditUnit(right),
          "delayed removal detaches the component before releasing its roster slot");
    check(f.manager.Kill(&firstUnit, false, -1) && !f.manager.EditUnit(left) && !ground->GetAllocationCount(),
          "immediate death releases the final cell");
    grid.Uninitialize();
    grid.Initialize(f.map.GetGridWidth(), f.map.GetGridHeight());
    auto& replacement = f.add(0);
    check(grid.GetLayerCount() == 1 && grid.GetUnits(center).size() == 1 &&
          grid.GetUnits(center).front() == GetComponentID(replacement) && replacement.id != left.GetID() &&
          !grid.IsUnitAt(left, center.x, center.y, UINT32_MAX) && !f.gameplay.calls && !f.map_random.calls,
          "reinitialization registers only the recycled serial without consuming RNG");
}

void test_lifetime() {
    Fixture f;
    auto& m = f.manager;
    auto& u = f.add(0);
    auto& survivor = f.add(0, {11, 10});
    auto& p = f.grants.players.at(0);
    check(!m.DestroyUnit(nullptr, true) && !m.Kill(nullptr, false, 3) && !m.DoDelayedDeath(u) &&
          !m.EditUnit({PlayerTypes(-1), first, ComponentID::UNIT}) && !m.EditUnit({PlayerTypes(0), UINT32_MAX, ComponentID::UNIT}) && !m.EditUnit({PlayerTypes(1), first, ComponentID::UNIT}) &&
          !m.EditUnit({PlayerTypes(0), third, ComponentID::UNIT}) && m.EditUnit({PlayerTypes(0), first, ComponentID::UNIT}) == &u && f.grants.players.size() == 1,
          "null, invalid player, missing unit and live component");
    check(u.health.id == first && u.health.owner == 0 && u.health.combat == 20, "health binding");
    Combat::ChangeDamage(u.health, 99, 7, f);
    check(!u.health.IsDead() && !u.operations.IsDelayedDeath() && f.deaths.empty(), "nonlethal damage");
    Combat::ChangeDamage(u.health, 1, 7, f);
    check(u.health.IsDead() && u.health.delayed_death && u.operations.IsDelayedDeath() &&
          u.operations.location == init::invalid && f.grants.occupants.GetUnits(center).empty() &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 0 &&
          p.movement.formations.contains(first) && p.movement.formations.at(first).GetLocation() == center &&
          p.units.size() == 2 && f.damage_events == 2, "lethal manager damage detaches only");
    const Component parent{PlayerTypes(0), third, ComponentID::CITY};
    m.GetPairings().AddChild(parent, GetComponentID(u));
    check(m.Kill(&u, true, 8) && m.GetPairings().GetNumChildren(parent) == 0 &&
          f.deaths == std::vector{first}, "repeat delayed kill still removes pairing");
    u.health.damage = 0;
    check(m.DoDelayedDeath(u) && !p.FindByID(first) && !p.movement.units.contains(first) &&
          !p.movement.formations.contains(first) &&
          p.FindByID(second) == &survivor && p.peak_units == 2 && f.deaths.size() == 1,
          "final cleanup tests only delayed flag");
    auto& replacement = f.add(0);
    check(replacement.id == 0x30000 && p.movement.units.at(replacement.id).formation == replacement.id &&
          p.units.begin()->first == replacement.id && p.Find(0) == &replacement &&
          p.FindByID(first) == &replacement && !p.FindByID(UINT32_MAX),
          "reuse increments serial, slot lookup ignores high word, iteration uses slot order");
    check(m.Kill(&replacement, false, 7) && m.DestroyUnit(&survivor, false) &&
          p.units.empty() && p.movement.units.empty() && p.movement.formations.empty() &&
          f.deaths == std::vector<Hash>{first, 0x30000, second},
          "immediate removal of live units");
    check(f.add(0).id == 0x40001 && f.add(0).id == 0x50000 && f.add(0).id == 0x60002 &&
          f.gameplay.seed == 34 && !f.gameplay.calls, "last freed first, then unused slots, no draws");
}

void test_children() {
    Fixture f;
    Components::Context context;
    Components::Game game(context, {});
    Pairings::RegisterComponent(game, "ObjectPairing", [] { return Pairings::CreateComponent().release(); });
    game.AddComponent(game.m_kComponentRegistry[game.pairing_index].m_kCreator(), "ObjectPairing");
    auto& pairs = Pairings::GetInstance(game);
    pairs.Initialize(&game);
    auto& m = f.manager;
    m.Initialize(&game);
    auto& dying = f.add(0);
    auto& a = f.add(0);
    auto& b = f.add(0);
    auto& other = f.add(1);
    const auto root = GetComponentID(dying);
    const auto key_a = GetComponentID(a);
    const auto key_b = GetComponentID(b);
    const Component ancestor{PlayerTypes(0), first, ComponentID::CITY}, missing{PlayerTypes(0), 81, ComponentID::UNIT};
    Pairings saved;
    saved.AddChild(ancestor, root);
    saved.AddChild(root, key_a);
    saved.AddChild(root, missing);
    saved.AddChild(root, key_b);
    std::stringstream bytes;
    Serialization::OStream out{bytes, {}, {}};
    out << saved;
    Serialization::IStream in{bytes, {}, {}};
    in >> pairs;
    check(&pairs == &m.GetPairings() && pairs.GetParent(root) == ancestor &&
          pairs.GetChildren(root) == std::vector{key_a, missing, key_b}, "restored game-owned links");
    std::vector<Component> removed;
    pairs.report = [&](auto, auto, auto child) { removed.push_back(child); };
    check(m.DestroyUnit(&dying, false) && f.deaths == std::vector{second, third, first} &&
          removed == std::vector{key_a, key_b, root} && pairs.GetChildren(root) == std::vector{missing},
          "child snapshot survives unlinking, missing lookup ignored, parent last");
    check(a.health.delayed_death && b.health.delayed_death && !other.health.delayed_death &&
          f.grants.players.at(0).units.size() == 2, "children always delayed");
    check(m.DoDelayedDeath(a) && Combat::DoDelayedDeath(b.health, m) && pairs.GetParent(key_a) == empty &&
          pairs.GetParent(key_b) == empty && pairs.GetParent(root) == empty &&
          f.gameplay.seed == 34 && !f.gameplay.calls && !f.map_random.calls, "restored child disposal without draws");

    Fixture g;
    auto& parent = g.add(0);
    auto& local = g.add(0);
    g.add(1);
    auto& foreign = g.add(1);
    g.manager.GetPairings().AddChild(GetComponentID(parent), GetComponentID(foreign));
    check(g.manager.Kill(&parent, true, 9) && local.health.delayed_death &&
          !foreign.health.delayed_death, "child ID lookup through parent owner");
}

void test_neighbors() {
    Fixture f;
    auto& m = f.manager;
    auto& victim = f.add(0);
    const auto near = f.map.GetAdjacentPlot(center, 0)->location;
    const auto far = f.map.GetAdjacentPlot(center, 5)->location;
    f.grants.occupants.AddUnit({PlayerTypes(1), 42, ComponentID::UNIT}, near, 0, f.map);
    f.add(1, near);
    f.add(1, near, 1);
    f.add(1, far);
    f.add(1, far);
    auto& groups = f.grants.players.at(1).movement.formations;
    for (auto id : {first, second, third}) groups.at(id).moved_into_zoc = true;
    std::vector<Hash> checked;
    f.events.clear();
    m.in_zoc = [&](Id owner, Hash group, PlotCoord location) {
        check(owner == 1 && location == (group == first ? near : far) &&
              !victim.health.delayed_death, "formation checked before removal");
        checked.push_back(group);
        return group == third;
    };
    Id garrison = 0, outer = 0;
    TurnDistrict district{4, garrison, outer};
    auto& tile = f.cities.plots.at(f.map.GetPlotIndex(near));
    tile.owner = 1;
    tile.city = true;
    m.districts.emplace(f.map.GetPlotIndex(near), District{{1, 44}, district});
    const auto key = GetComponentID(victim);
    m.GetPairings().AddChild({PlayerTypes(0), first, ComponentID::CITY}, key);
    m.best_defender = [&](Id, PlotCoord) {
        check(m.GetPairings().GetParent(key) == empty && !victim.health.delayed_death &&
              checked == std::vector{first, third}, "siege after formation and pairing checks");
        return true;
    };
    check(m.DestroyUnit(&victim, true) && district.besieged &&
          !groups.at(first).HasMovedIntoZOC() && groups.at(second).HasMovedIntoZOC() &&
          groups.at(third).HasMovedIntoZOC(), "same layer, flagged groups only");
    using enum Simulation::Movement::EventType;
    check(f.events == std::vector<Simulation::Movement::Event>{{formation_zoc, first, 0}, {formation_zoc, third, 1}},
          "direction order and unchanged true flag reported");
}

void test_siege() {
    Fixture f;
    auto& m = f.manager;
    Id garrison = 0, outer = 0;
    TurnDistrict state{9, garrison, outer};
    District district{{1, 17}, state, true};
    check(!m.IsBesieged(district, center), "city protection first");
    district.siege_protection = false;
    m.best_defender = [](Id, PlotCoord) { return true; };
    check(m.IsBesieged(district, center), "defender query");
    m.best_defender = [](Id, PlotCoord) { return false; };
    Id controls = 0;
    m.enemy_or_zoc = [&](Id, PlotCoord) { ++controls; return false; };
    const auto adjacent = f.map.GetAdjacentPlot(center, 5)->location;
    f.add(0, adjacent, 1);
    check(!m.IsBesieged(district, center) && controls == 6, "gap, inspect all passable surface neighbors");
    f.add(0, adjacent);
    m.auto_siege = [](const GameCore::Unit::Instance& u) { return u.layer == 0; };
    m.at_war = [](Id a, Id b) { return a == 1 && b == 0; };
    check(m.IsBesieged(district, center) && controls == 11, "auto siege despite earlier gap");
    m.at_war = [](Id, Id) { return false; };
    check(!m.IsBesieged(district, center), "auto siege needs war");
    f.cities.plots.at(f.map.GetPlotIndex(adjacent)).impassable = true;
    m.enemy_or_zoc = [&](Id, PlotCoord p) { return p != adjacent; };
    check(m.IsBesieged(district, center), "impassable gap excluded");
    std::vector<bool> reports;
    m.report_siege = [&](WorkerCityID key, bool value) {
        check(key == district.city && state.besieged == value, "siege stored before report");
        reports.push_back(value);
    };
    m.SetSiegeStatus(district, true);
    m.SetSiegeStatus(district, true);
    m.SetSiegeStatus(district, false);
    check(reports == std::vector<bool>{true, false}, "reports only on change");

    const auto& plot = *f.map.GetPlot(10, 6);
    auto& tile = f.cities.plots.at(plot.index);
    tile.city = true;
    tile.owner = 1;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged, "missing district");
    m.districts.emplace(plot.index, district);
    m.CheckSiegePlot({6, 6}, 0, plot);
    m.CheckSiegePlot(plot.location, 0, plot);
    m.CheckSiegePlot(center, 1, plot);
    tile.owner = -1;
    m.CheckSiegePlot(center, 0, plot);
    tile.owner = 1;
    tile.city = false;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged, "outside radius, center, own, unowned and non-city filters");
    tile.city = true;
    m.CheckForSiegeNear(center, 0);
    check(state.besieged && reports.size() == 3, "radius three included");
    m.districts.at(plot.index).siege_protection = true;
    m.CheckSiegePlot(center, 0, plot);
    check(!state.besieged && reports.size() == 4, "siege lifted");
}
} // namespace

int main() {
    try {
        test_component();
        test_formations();
        test_formation_lifetime();
        test_formation_delta();
        test_archive_links();
        test_path_projection();
        test_create_at_plot();
        test_pairings();
        test_promotions();
        test_registered_positions();
        test_lifetime();
        test_children();
        test_neighbors();
        test_siege();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
