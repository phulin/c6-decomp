#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Effects/CityCombat.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/History/Results.hpp"
#include "GameCore/Game/History/Stream.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Effects/UnitHealing.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::MeleeOperations;
using RangedOperations::Type;
using RangedOperations::Slot;
using Stage = RangedOperations::Step;
namespace ops = SkipTurn;
constexpr PlotCoord from{17, 11}, to{18, 12};
constexpr Hash attacker = 131073, defender = 65536;
constexpr Id enemy = 63;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

UnitOperations::Definitions definitions() {
    std::vector<GameCore::Definition::UnitOperation> rows;
    for (Hash i = 0; i < 19; ++i) rows.push_back({0x10000000 + i});
    rows.push_back({ops::move_to_hash});
    return UnitOperations::Definitions{std::move(rows)};
}

struct Fighter {
    Simulation::Movement::Player& player;
    GameCore::Unit::Instance& unit;
    Simulation::Movement::Unit& move;
    ops::Context context;
    GameCore::Pathfinder::ResultNodeArray path;
    ops::FormationState group;
    GameCore::Unit::Operations::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance;
    bool promote = false, notice = false;
    GameCore::Unit::Experience xp;
    Actor actor;

    Fighter(Initialization::GrantPlayer& owner, Id player_id, Hash id, PlotCoord location,
            PlayerPromotions& promotions, ops::Effects& effects)
        : player(owner.movement), unit(owner.units.emplace(id,
              GameCore::Unit::Instance{player_id, 0, id}).first->second),
          move(player.units[id]),
          context{player_id, id, 0, -1, 1, -1, 19, true, true, true, false, false, true, true, 1, 1},
          group{player.formations[id], location, {}},
          orders{move, unit.operations, &path, context, effects, &group},
          turn{move, unit.health, unit.operations}, maintenance{turn},
          xp{unit, unit.health, promotions, promote, notice}, actor{orders, maintenance, {xp}} {
        group.find = [this](Hash) { return &orders; };
        group.formation.members = {id};
        group.formation.remaining_q8 = move.remaining_q8 = 512;
        move.formation = id;
        move.domain = group.formation.domain = 2;
        move.base_moves = 2;
        move.type = move.formation_class = unit.layer = 0;
        move.owner = player_id;
        move.activity = ops::awake;
        move.combat = unit.health.combat = 20;
        move.can_attack = group.formation.can_attack = true;
        unit.health.barbarian = player_id == enemy;
        unit.operations.location = turn.location = location;
        context.visible_to_any_human = [](PlotCoord) { return true; };
        context.visible_to_owner = [](const auto&) { return true; };
    }
};

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects {
    using Id = RangedOperations::Id;
    Simulation::Map::LiveCityMap grid{44, 26, true, false};
    GameCore::Map::Improvement::Yields tiles{grid, defs};
    GameCore::Map::Player::Visibility::Manager vision{game};
    GameCore::Unit::Sight::Manager sight{grants, tiles, vision};
    PromotionUnitType promoted_types[1]{};
    PlayerPromotions promotions{gameplay, 5, promoted_types, {}};
    Fighter a;
    Fighter d;
    GameCore::Rules::Players::Shared::Instance placement{grid, a.group.formation, a.player.units, 0, 0};
    std::vector<Simulation::Movement::Plot> terrain;
    std::vector<const Unit*> occupants;
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Combat::Manager combat_world{sight, gameplay, *this, *this,
        [&](const auto& u) -> Actor& { return &u == &a.move ? a.actor : d.actor; },
        [&](const auto&) -> const GameCore::Rules::Players::Shared::Instance& { return placement; }, {}};
    GameCore::Pathfinder::TwoLayer finder{{44, 26, true, false}, {false, true}};
    ops::MoveServices moves{a.player, *this};
    UnitOperations::Definitions rows = definitions();
    UnitOperations::Registry registry{rows};
    std::vector<Stage> stages;
    std::vector<Id> hits, kills, joint;
    std::vector<Hash> reports;

    Fixture(Hash id = attacker, PlotCoord start = from, PlotCoord finish = to, Hash cityID = 42)
        : Test::ConstructionFixture(cityID), a(grants.State(0), 0, id, start, promotions, *this),
          d(grants.State(enemy), enemy, defender, finish, promotions, *this) {
        game.map = &grid;
        cities.plots.resize(grid.GetPlotCount());
        game.visibility = &vision;
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, enemy};
        for (auto* f : {&a, &d}) {
            const auto owner = f->unit.owner;
            processor.players[owner].valid = processor.players[owner].alive = true;
            placement.players[owner] = {&f->player, true, true, owner, true};
            f->context.map = &grid;
            grants.occupants.AddUnit({PlayerTypes(owner), f->unit.id, ComponentID::UNIT}, f->turn.location, 0, grid);
            ++grants.layer_zero_counts[grid.GetPlotIndex(f->turn.location)];
        }
        vision.Initialize(44, 26, true, false);
        vision.effects.team_visibility = [](const auto&) { return false; };
        vision.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, grid.GetPlotIndex(finish), 1);
        terrain.resize(grid.GetPlotCount());
        for (Hash i = 0; i < terrain.size(); ++i) {
            terrain[i].location = grid.GetPlot(i)->location;
            terrain[i].terrain_cost = 1;
        }
        placement.definitions[0] = {};
        placement.relations.player_count = 64;
        placement.relations.war_types.resize(2016, 0);
        placement.relations.alliance_types.resize(2016, -1);
        placement.plot = [&](PlotCoord p) -> const Simulation::Movement::Plot& { return terrain.at(grid.GetPlotIndex(p)); };
        placement.location = [&](const Unit& u) { return combat_world.actor(u).orders.operations.location; };
        placement.delayed_death = [&](const Unit& u) { return combat_world.actor(u).orders.operations.IsDelayedDeath(); };
        placement.occupants = [&](PlotCoord p, Id layer) -> Simulation::Movement::Occupants {
            occupants.clear();
            for (const auto& key : grants.occupants.GetUnits(p, layer))
                occupants.push_back(&grants.State(int(key.GetOwner())).movement.units.at(key.GetID()));
            return occupants;
        };
        placement.visible = [](Id, PlotCoord) { return true; };
        placement.hidden_visible = [](Id, PlotCoord) { return false; };
        combat_world.effect = [&](Stage step, const GameCore::Combat::Results&) { stages.push_back(step); };
        combat_world.joint_war_xp = [&](Id owner, Id, PlotCoord, Id) { joint.push_back(owner); };
        a.orders.moves = &moves;
        moves.finder = &finder;
        moves.BindPlacement(placement);
        combat_world.BindMoveTo(moves);
        moves.edge = [&](PlotCoord x, PlotCoord y) {
            return GameCore::Rules::Movement::Instance{{1, 2, 2, 2}, {44, 26, true, false}, placement.plot(x),
                                  placement.plot(y), {}, false, false, false, {}};
        };
        moves.slowed_by_zoc = [](auto, auto, auto) { return false; };
        moves.tutorial = [](auto&, auto) { return 0; };
        moves.in_zoc = [](auto) { return false; };
        moves.children = [](auto&) { return std::vector<ops::Child>{}; };
        auto& q = finder.path.queries;
        q.edge = moves.edge;
        q.is_automated = [](auto) { return false; };
        q.canyon = [](auto) { return false; };
        q.revealed = [](auto) { return true; };
        q.feature = [](auto) { return std::nullopt; };
        q.renewal_zoc = q.slowed_by_zoc = [](auto, auto) { return false; };
        auto& effects = moves.ordinary;
        effects.remove = [&](auto& m, auto p) {
            grants.occupants.RemoveUnit({PlayerTypes(m.unit.owner), m.context.unit_id, ComponentID::UNIT}, p, 0);
        };
        effects.add = [&](auto& m, auto p) {
            grants.occupants.AddUnit({PlayerTypes(m.unit.owner), m.context.unit_id, ComponentID::UNIT}, p, 0, grid);
        };
        effects.report_move = [&](auto& m, auto) { reports.push_back(m.context.unit_id); };
        effects.update_sight = effects.improvement_moved = [](auto&, auto) {};
        effects.aftermath = [](auto&, auto, auto) {};
        effects.fortification_grants = [](auto) { return std::vector<Id>{}; };
        registry.Initialize();
        check(GameCore::Unit::Operations::MoveTo::Register(registry), "register Move To");
        registry.Bind(a.context);
        registry.Bind(d.context);
        gameplay.seed = 0xb3d48262;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.SetSynchronous(true);
    }

    GameCore::Combat::Results result() { return {&a.actor, &d.actor, nullptr, to, Type::melee}; }

    void Kill(Combat::MeleeUnit& victim, bool delay, Id killer) override {
        check(delay && killer != victim.owner, "delayed enemy kill");
        kills.push_back(killer);
        lifetime.Kill(victim, delay, killer);
    }
    void DamageChanged(const Combat::MeleeUnit& u, Id, Id, Id) override { hits.push_back(u.owner); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

std::uint64_t fingerprint(std::string_view bytes) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : bytes) hash = (hash ^ c) * 1099511628211ull;
    return hash;
}

constexpr PlotCoord approach{29, 1}, center{29, 0};
constexpr Hash invader = 196610;

struct Siege : Fixture, CityEndEffects {
    using Id = RangedOperations::Id;
    using Site = RangedOperations::Site;
    CityTransfer::World transfers{cities};
    Conquest conquest{transfers};
    Simulation::Movement::Plot& target = terrain.at(grid.GetPlotIndex(center));
    Site& site = target.district.emplace(Site{1, 8 * 256, true, true, false, true});
    Id garrison = 0, wall = 0;
    TurnDistrict damage{196609, garrison, wall};
    District district{site, damage, *this};
    std::vector<Hash> changes;
    bool raze = false;

    Siege() : Fixture(invader, approach, center, 65536) {
        grants.occupants.RemoveUnit({PlayerTypes(enemy), defender, ComponentID::UNIT}, center, 0);
        config.slots[0].level = config.slots[1].level = Initialization::major;
        game.lists.majors = game.lists.alive = game.lists.ever_alive = {0, 1};
        game.players[0].era = 2;
        game.players[1].era = 3;
        for (const auto id : {0, 1}) {
            auto& p = processor.players[id];
            p.valid = p.alive = p.major = p.human = true;
        }
        placement.players[1] = {&grants.State(1).movement, true, true, 1, true};
        placement.players[1].blocked_entry = {false};
        placement.relations.permanent.resize(2016);
        target.owner = target.city_owner = 1;
        target.city = true;
        a.unit.health.major = true;
        damage.city_center = true;
        damage.garrison_max = 200;
        district.location = center;
        combat_world.conquest = &conquest;
        combat_world.district = [&](const Site& s) -> District& {
            check(&s == &site, "defender from live placement");
            return district;
        };
        cities.center_district = 0;
        cities.workers = [](auto& city) {
            WorkerInputs inputs{city.key};
            inputs.food_surplus_q8 = [] { return 0; };
            return inputs;
        };
        conquest.after_transfer = [&](Id old, auto& city) {
            check(old == 1 && city.key.owner == 0, "conquest changes owner");
            target.owner = target.city_owner = site.owner = city.key.owner;
        };
        gameplay.seed = 0x85de4f29;
        gameplay.calls = 604;
    }
    GameCore::City::Instance& create() {
        transfers.RefreshViews();
        auto* old = cities.Create(1, {1, false, false, Initialization::none, 1, "Port"}, center, false);
        check(old != nullptr, "target city created");
        CityTransfer::SetOwnerBeforeOccupation(*old, 1);
        transfers.RefreshViews();
        return *old;
    }
    GameCore::Combat::Results result() { return {&a.actor, nullptr, &district, center, Type::melee}; }
    void StartDestroy(Hash, Id) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(Id, Hash) override { return &damage; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(Id, Hash, Hash) override {}
    Id GarrisonHeal() const override { return 0; }
    bool IsMajor(Id id) const override { return processor.players.at(id).major; }
    bool CanRaze(Hash, Id) const override { return raze; }
    void ReportDamage(Hash id, Hash type, Id, Id) override {
        check(id == damage.id && !hits.empty(), "attacker damaged before district");
        changes.push_back(type);
    }
};

void siege_archive() {
    for (int initial : {-1, 0, 99, 199}) {
        Siege f;
        const bool capture = initial == 199;
        const bool walls = initial == 0 || initial == 99;
        if (walls) {
            f.site.base_defense_q8 += 3 * 256;
            f.damage.outer_max = 100;
            f.wall = initial;
        }
        std::string order;
        std::vector<std::vector<Id>> candidates;
        std::vector<Id> claims;
        if (capture) {
            f.garrison = 199;
            // The attacker's original capital occupies slot zero in this archive.
            auto& owner = f.cities.players[0];
            owner.cities.Slots().Generation() = 65536;
            f.yields.cities.front().key = f.city.key;
            f.plot.city_id = f.city.key.id;
            f.city.view.location = f.city.identity.location;
            f.city.faith.Initialize(f.city.view);
            f.game.players[0].city_order.push_back(f.city.key.id);
            f.cities.SetAsCapital(f.city, true);
            f.transfers.RefreshViews();
            // Resolve the archived coast, hills and bonus-resource values on
            // the same map that receives the old and replacement cities.
            f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                             {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
            f.defs.terrain_changes = {{100, {PlotYield::production, 1}},
                                      {101, {PlotYield::food, 1}}, {101, {PlotYield::gold, 1}}};
            f.defs.resources[0].changes = {PlotYield::Change{2, 2}};
            f.tiles.players.slots[0] = {0, &f.viewer};
            for (Id index = 0; index < Id(f.tiles.plots.size()); ++index) {
                const bool water = index != 29 && index != 73 && (index < 116 || index > 118);
                f.tiles.plots[index].terrain = water ? 1 : 0;
            }
            for (Id index : {26, 28, 71, 73, 113, 114}) f.tiles.plots[index].resource = index == 73 ? 1 : 0;
            f.cities.BindPlotYields(f.tiles);
            check(f.cities.Create(1, {1, true, true}, {28, 16}, false), "defender capital");
            auto& source = f.create();
            check(source.key == WorkerCityID{1, 131073}, "noncapital defender");
            // The map ends at row zero. The source has four neighbors and
            // two more plots in its before-map record. Restore both claims.
            for (Id i : {71, 117}) f.cities.AnnexPlot(source, f.grid.GetPlot(i)->location);
            f.cities.starting_tiles[Initialization::major] = 6;
            f.cities.buyable = [&](const auto& city) {
                candidates.push_back(f.cities.BuyablePlots(city));
                return candidates.back();
            };
            f.cities.annex_signal = [&](Id owner, auto&, const GameCore::Map::IInstance::Plot& p, auto) {
                check(owner == 0, "transfer placement annexes for new owner");
                claims.push_back(p.index);
            };
            f.conquest.before_transfer = [&](Id owner, auto& city, Actor* a) {
                check(owner == 0 && city.key.owner == 1 && f.garrison == 200 && a->xp.state.points == 10,
                      "city capture sees the applied damage and XP");
                order += 'b';
            };
            f.transfers.effects.notify = [&](Id owner, Hash type, const auto& city) {
                check(owner == 0 && type == 0xdac0133b && city.key.owner == 0, "Consider Raze notification");
                order += 'n';
            };
        }
        f.combat_world.joint_war_xp = [&](Id owner, Id rival, PlotCoord location, Id xp) {
            check(owner == 1 && rival == 0 && location == center && !xp, "district joint war XP");
            order += 'j';
        };
        ops::Request request;
        check(GameCore::Unit::Operations::MoveTo::MakeRequest(f.registry, center, request), "siege Move To request");
        request.parameters->modifiers = 16;
        std::ostringstream body, before, after;
        UnitOperations::Codec{f.registry}.PutInBufferBody(body, {0, invader, request, ops::InsertMode::use_request});
        check(body.str().size() == 40 && fingerprint(body.str()) == 0xb5d939518061640eull, "city order archive");
        f.gameplay.Write(before);
        check(f.a.orders.Execute(request) == ops::Result::continued, "siege Move To queued");
        f.gameplay.Write(after);
        check(fingerprint(before.str()) == 0x5b2879db371e9412ull, "siege RNG entry");
        check(fingerprint(after.str()) == (capture ? 0xf4b30a7bc9836a35ull : 0xe26e895584f82fc6ull),
              "siege archive RNG exit");
        check(f.a.unit.health.damage == (walls ? 20 : capture ? 12 : 18) &&
              f.a.xp.points == (capture ? 10 : 3), "Warrior wounds and XP");
        check(f.a.orders.operations.location == (capture ? center : approach) &&
              !f.a.move.remaining_q8 && !f.a.move.attacks_remaining &&
              f.a.orders.operations.queue.empty(), "siege order consumed");
        check(f.garrison == (capture ? 200 : initial == 0 ? 1 : walls ? 44 : 50) &&
              f.wall == (initial == 99 ? 100 : walls ? 6 : 0), "garrison and outer damage");
        const std::vector<Hash> both{TurnDistrict::outer, TurnDistrict::garrison};
        check(f.changes == (walls ? both : std::vector<Hash>{TurnDistrict::garrison}) &&
              order == (capture ? "jbn" : "j"), "ordered district damage and handoff");
        if (capture) {
            check(candidates == std::vector<std::vector<Id>>{{71}, {116, 117, 118}} &&
                  claims.size() == 6 && claims[4] == 71 && claims[5] == 118 &&
                  f.gameplay.calls == 609 && f.gameplay.seed == 0xe5affbba,
                  "three combat rolls then singleton resource and tied hills claims");
            std::vector<Id> captured;
            for (Id i = 0; i < Id(f.cities.plots.size()); ++i) {
                const auto& tile = f.cities.plots[i];
                if (tile.purchased == WorkerCityID{0, 131073}) {
                    check(tile.working == tile.purchased && tile.owner == 0, "new working city and owner");
                    captured.push_back(i);
                }
            }
            check(captured == std::vector<Id>{28, 29, 30, 71, 72, 73, 117, 118},
                  "after-map includes restored territory and new hill");
            auto* city = f.transfers.Find(*f.cities.plots.at(f.grid.GetPlotIndex(center)).purchased);
            check(city && city->key == WorkerCityID{0, 131073} && CityTransfer::GetOwnerBeforeOccupation(*city) == 1 &&
                  f.transfers.state(*city).activation.GetJustConqueredFrom() == 1 &&
                  f.transfers.state(*city).garrison_damage == 100 && !f.transfers.IsOccupied(*city, true) &&
                  f.game.players[1].city_order.size() == 1, "recipient waiting for disposition");
        }
    }
}

constexpr Hash class_a = 0x81440001, class_b = 0x81440002;

void wall_modifiers() {
    Siege f;
    auto& a = f.a.actor;
    check(!a.IsBypassWalls() && !a.IsEnableWallAttack() && !a.GetIgnoreRangedVsDistrictPenalty(),
          "default unit wall modifiers");
    a.bypass_walls = a.ignore_district_penalty = true;
    check(a.IsBypassWalls() && !a.IsEnableWallAttack() && a.GetIgnoreRangedVsDistrictPenalty(),
          "independent bypass and ranged flags");
    a.bypass_walls = false;
    a.enable_wall_attack = true;
    check(a.IsEnableWallAttack() && !a.IsBypassWalls(), "independent melee flag");

    RangedOperations::CityWalls city{f.city};
    RangedOperations::PlayerWalls player;
    const RangedOperations::PromotionClasses classes{{class_a, class_b}};
    check(classes.Find(1) == &classes.hashes[1] && classes.Find(class_a) == &classes.hashes[0] &&
          !classes.Find(UINT32_MAX), "class reference by index or hash");
    check(classes.GetTypeIndex(0) == 0 && classes.GetTypeIndex(class_b) == 1 &&
          classes.GetTypeIndex(2) == -1 && classes.GetTypeIndex(UINT32_MAX) == -1 &&
          classes.GetIndex(class_a) == 0 && classes.GetIndex(0x7ff) == -1, "promotion class index");
    player.attack_by_class = {-1, 2};
    check(!player.GetEnableWallAttackWholeGamePromotionClass(0) &&
          player.GetEnableWallAttackWholeGamePromotionClass(1), "class uses collection index");
    auto& faith = f.grants.State(0).religion;
    faith.WallAttackCountsByClass().assign(1, 1);
    check(faith.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(class_a), classes) &&
          !faith.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(class_b), classes) &&
          !faith.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(UINT32_MAX), classes),
          "religion class lookup rejects missing and out of range classes");
    for (Id count : {-1, 0, 1}) {
        f.city.prevent_bypass = faith.WallAttackCount() = faith.WallAttackCountsByClass()[0] = count;
        f.city.prevent_melee = -count;
        check(city.GetPreventBypassOuterDefenses() == (count > 0) &&
              city.GetPreventMeleeAttackOuterDefenses() == (count < 0) &&
              faith.GetEnableWallAttackWholeGameSameReligion() == (count > 0) &&
              faith.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(class_a), classes) == (count > 0),
              "signed city and religion counts require positive values");
    }
}

void adjacent_walls() {
    Siege f;
    auto& w = f.combat_world;
    auto& d = f.district;
    auto& a = f.a.actor;
    auto& roster = f.grants.State(0);
    const auto east = f.grid.GetAdjacentPlot(center, 1)->location;
    Fighter support(roster, 0, 3, approach, f.promotions, f);
    Fighter dead(roster, 0, 4, approach, f.promotions, f);
    Fighter other_layer(roster, 0, 5, approach, f.promotions, f);
    Fighter next_direction(roster, 0, 6, east, f.promotions, f);
    dead.unit.operations.delayed_death = true;
    w.actor = [&](const Unit& u) -> Actor& {
        for (auto* fighter : {&f.a, &support, &other_layer, &next_direction})
            if (&u == &fighter->move) return fighter->actor;
        throw std::runtime_error("ineligible occupant reached support lookup");
    };
    auto& map = f.grants.occupants;
    map.AddUnit({PlayerTypes(0), 789, ComponentID::UNIT}, approach, 0, f.grid);
    map.AddUnit({PlayerTypes(enemy), defender, ComponentID::UNIT}, approach, 0, f.grid);
    map.AddUnit({PlayerTypes(0), 4, ComponentID::UNIT}, approach, 0, f.grid);
    map.AddUnit({PlayerTypes(0), 3, ComponentID::UNIT}, approach, 0, f.grid);
    map.AddUnit({PlayerTypes(0), 5, ComponentID::UNIT}, approach, 8, f.grid);
    map.AddUnit({PlayerTypes(0), 6, ComponentID::UNIT}, east, 0, f.grid);
    std::vector<Hash> visits;
    const auto visit = [&](const Actor* u) {
        visits.push_back(u->xp.state.unit.id);
        return u == &other_layer.actor;
    };
    check(w.TestAdjacentEnemyUnits(d, a, visit) && visits == std::vector<Hash>{invader, 3, 5},
          "direction, layer index, insertion order and early exit");
    visits.clear();
    check(!w.TestAdjacentEnemyUnits(d, a, [&](const Actor* u) { visit(u); return false; }) &&
          visits == std::vector<Hash>{invader, 3, 5, 6}, "skip missing, foreign and delayed units");
    std::ranges::fill(f.placement.relations.war_types, -1);
    visits.clear();
    check(!w.TestAdjacentEnemyUnits(d, a, visit) && visits.empty(), "peace skips the scan");
    std::ranges::fill(f.placement.relations.war_types, 0);

    w.promotion_classes.hashes = {class_a, class_b};
    auto& provider = other_layer.actor;
    provider.bypass_classes = {{class_a, 2}, {UINT32_MAX, 1}};
    provider.wall_attack_classes = {{class_b, 1}, {UINT32_MAX, 1}};
    check(provider.HasBypassWallsPromotionClass(0, w.promotion_classes) &&
          !provider.HasBypassWallsPromotionClass(class_b, w.promotion_classes) &&
          !provider.HasBypassWallsPromotionClass(UINT32_MAX, w.promotion_classes) &&
          provider.HasEnableWallAttackPromotionClass(1, w.promotion_classes) &&
          !provider.HasEnableWallAttackPromotionClass(class_a, w.promotion_classes) &&
          !provider.HasEnableWallAttackPromotionClass(UINT32_MAX, w.promotion_classes),
          "defined promotion class and membership required");
    check(!w.BypassSupport(nullptr, class_a) && !w.MeleeSupport(nullptr, class_b) &&
          w.BypassSupport(&provider, class_a) && !w.MeleeSupport(&provider, class_a) &&
          !w.BypassSupport(&provider, class_b) && w.MeleeSupport(&provider, class_b),
          "distinct class predicates");
    f.promoted_types[0].promotion_class = 0;
    check(w.CanBypassOuterDefenses(d, a) && !w.CanMeleeAttackOuterDefenses(d, a),
          "attacker class grants bypass only");
    f.promoted_types[0].promotion_class = class_b;
    check(!w.CanBypassOuterDefenses(d, a) && w.CanMeleeAttackOuterDefenses(d, a),
          "attacker class grants melee only");
    f.promoted_types[0].promotion_class = 0x99999999;
    check(!w.CanBypassOuterDefenses(d, a) && !w.CanMeleeAttackOuterDefenses(d, a),
          "missing class reference");
    provider.bypass_walls = provider.enable_wall_attack = true;
    check(w.BypassSupport(&provider, UINT32_MAX) && w.MeleeSupport(&provider, UINT32_MAX) &&
          w.CanBypassOuterDefenses(d, a) && w.CanMeleeAttackOuterDefenses(d, a),
          "general support works without a class reference");
    map.RemoveUnit({PlayerTypes(0), 5, ComponentID::UNIT}, approach, 8);
    map.AddUnit({PlayerTypes(0), 5, ComponentID::UNIT}, center, 8, f.grid);
    check(!w.CanBypassOuterDefenses(d, a) && !w.CanMeleeAttackOuterDefenses(d, a) &&
          f.gameplay.calls == 604, "center is excluded and queries consume no draws");
}

void wall_damage() {
    Siege f;
    auto& w = f.combat_world;
    auto& d = f.district;
    auto& a = f.a.actor;
    auto r = f.result();
    r.attack.strength.base_q8 = r.defense.strength.base_q8 = 20 * 256;
    f.damage.outer_max = 100;
    auto& city = f.create();
    RangedOperations::CityWalls walls{city};
    d.walls = &walls;
    a.bypass_walls = a.enable_wall_attack = true;
    const auto inner = [&] { return w.CalculateDamage(r, TurnDistrict::garrison, nullptr); };
    const auto outer = [&] { return w.CalculateDamage(r, TurnDistrict::outer, nullptr); };
    check(inner() == 30 && outer() == 30, "adjacent attacker can supply its own effects");
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), {}};
    GameEffects::Effects::AdjustCityPreventBypassOuterDefenses bypass;
    GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses melee;
    check(bypass.Initialize(params) && bypass.Apply(&city) && w.GetDefenseType(d, a) == TurnDistrict::garrison &&
          inner() == 1 && outer() == 30, "bypass prevention affects damage independently of target defense");
    check(bypass.Remove(&city) && melee.Initialize(params) && melee.Apply(&city) &&
          inner() == 30 && outer() == 4, "melee prevention does not prevent bypass");
    check(melee.Remove(&city) && inner() == 30 && outer() == 30, "restored wall support");
    CityTransfer::Player defenderPlayer{f.transfers, 1};
    CityTransfer::Roster roster{defenderPlayer};
    PlayerBuildingProduction buildings;
    w.wall_effects[1].buildings = &buildings;
    f.transfers.city_rules.at(1).buildings = &buildings;
    definition->arguments = {{"DefenseValue", "400"}};
    GameEffects::Effects::AdjustCitiesUrbanDefenses steel;
    check(steel.Initialize(params) && steel.Apply(&f.game.players[1]) && inner() == 1 && outer() == 4 &&
          steel.Remove(&f.game.players[1]) && inner() == 30 && outer() == 30,
          "Steel suppresses both forms of wall support until removed");
    buildings.urban_defenses = -1;
    check(inner() == 1 && outer() == 4, "any nonzero urban value suppresses both effects");
    d.free_cities = true;
    Components::Context context;
    Components::Game registry(context, {});
    registry.AddComponent(std::make_unique<GameCore::FreeCities::Manager>(), "FreeCitiesManager");
    registry.free_cities_index = 0;
    f.game.components = &registry;
    auto& free = *GameCore::FreeCities::Manager::Edit(registry);
    d.location = f.grid.GetAdjacentPlot(approach, 1)->location;
    auto& free_city = free.cities.emplace_back();
    free_city.index = 0;
    free_city.location = d.location;
    free_city.alive = true;
    free_city.urban_defenses = 200;
    check(inner() == 30 && outer() == 30, "free city missing at city center ignores owner and district values");
    free.cities[0].location = center;
    check(inner() == 1 && outer() == 4, "free city defenses queried at owning city");
    w.religions = &f.religions;
    auto& player = f.grants.State(0).religion;
    w.promotion_classes.hashes = {class_a, class_b};
    f.promoted_types[0].promotion_class = class_b;
    player.WallAttackCountsByClass().assign(2, 0);
    player.ChangeEnableWallAttackWholeGameSameReligionPromotionClass(1, GameCore::UnitPromotionClassTypes(1));
    city.faith.majority = 7;
    f.religions.religions.Edit() = {{7, 1, center}, {9, 0, from}};
    check(outer() == 4, "religion grant requires equality with attacker founded religion");
    city.faith.majority = 9;
    check(outer() == 30, "class religion grant overrides urban suppression");
    f.promoted_types[0].promotion_class = class_a;
    check(outer() == 4, "matching religion with different class");
    CityTransfer::Player attackingPlayer{f.transfers, 0};
    CityTransfer::Roster attackingRoster{attackingPlayer};
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
    auto subject = std::make_shared<GameEffects::Objects::Player>(objects, f.game.GetPlayer(0), 0, 0);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> factory;
    auto grant = factory.Create(params);
    f.promoted_types[0].promotion_class = UINT32_MAX;
    check(grant && grant->Apply(subject, 1) && outer() == 30 && grant->Remove(subject, 1) &&
          outer() == 4 && grant->Apply(subject, 1), "general religion grant works without class");
    f.religions.religions.Edit().clear();
    city.faith.majority = Simulation::Religion::none;
    check(outer() == 30, "absent religions compare equal");
    d.walls = nullptr;
    a.enable_wall_attack = false;
    check(outer() == 4, "missing owning city skips faith and prevention queries");
    r.type = Type::ranged;
    check(outer() == 15, "ranged percentage");
    a.ignore_district_penalty = true;
    check(outer() == 30, "ranged exemption uses bombard percentage");
    r.type = Type::bombard;
    check(outer() == 30, "bombard percentage");
    r.type = Type::none;
    check(outer() == 0 && f.gameplay.calls == 604, "unrecognized subtype has zero wall percentage");
    GameCore::Random expected;
    expected = f.gameplay;
    expected.Get(12);
    check(w.CalculateDamage(r, TurnDistrict::outer, &f.gameplay) == 0 &&
          f.gameplay.seed == expected.seed && f.gameplay.calls == 605, "zero percentage still consumes a draw");
    r.type = Type::religious;
    check(w.CalculateDamage(r, TurnDistrict::outer, &f.gameplay) == 0 &&
          f.gameplay.seed == expected.seed && f.gameplay.calls == 605, "rejection consumes no draw");
    r.type = Type::melee;
    f.site.owner = -1;
    check(w.CalculateDamage(r, TurnDistrict::outer, &f.gameplay) == 0, "unowned site rejected");
    f.site.owner = 1;
    f.a.move.owner = -1;
    check(w.CalculateDamage(r, TurnDistrict::garrison, &f.gameplay) == 0 &&
          f.gameplay.seed == expected.seed && f.gameplay.calls == 605, "missing owners preserve RNG");
}

void district_generation() {
    Siege f;
    auto& w = f.combat_world;
    auto r = f.result();
    f.site.base_defense_q8 = 20 * 256;
    f.damage.outer_max = 100;
    w.GenerateMeleeUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.damage_to == 30 && r.GetDamageFrom(Slot::defender) == 30 &&
          r.defense.damage_to == 1 && r.defense.outer == 4 &&
          r.defense_type == TurnDistrict::outer && r.attack.era == 2 && r.defense.era == 3 &&
          r.retaliates && !r.advances && r.attack.xp == 3 && !r.defense.xp &&
          f.gameplay.calls == 604 && f.stages == std::vector<Stage>{Stage::propose, Stage::forget},
          "average melee against intact walls");
    auto& d = f.district;
    const auto outer = [&] { return w.CalculateDamage(r, TurnDistrict::outer, nullptr); };
    auto& city = f.create();
    RangedOperations::CityWalls walls{city};
    d.walls = &walls;
    f.a.actor.enable_wall_attack = true;
    check(outer() == 30, "adjacent melee support");
    city.prevent_melee = 1;
    check(outer() == 4, "support suppressed");
    w.promotion_classes.hashes = {class_a, class_b};
    f.promoted_types[0].promotion_class = class_b;
    auto& player = w.wall_effects[0];
    player.attack_by_class = {-1, 1};
    check(outer() == 30, "permanent promotion class override");
    player.attack_by_class[1] = 0;
    auto& units = f.grants.State(0);
    units.wall_attack_by_class = {0, 0};
    Test::DefinitionContext catalog{f.game};
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::UnitPromotionClass>();
    row->SetPromotionClassType("CLASS_B");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::UnitPromotionClassCollection&>(
        GameCore::Definitions::GetUnitPromotionClassDefinitions()).push_back(std::move(row));
    CityTransfer::Player attacking{f.transfers, 0};
    CityTransfer::Roster roster{attacking};
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    f.processor.players[0].valid = true;
    Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = objects.MakeObject(&f.game.players[0]);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->arguments = {{"PromotionClass", "CLASS_B"}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> factory;
    auto grant = factory.Create({effects, std::make_shared<Modifiers::DefinitionRef>(def), {}});
    check(grant && !grant->Apply({}, 1) && grant->Apply(subject, 1) && outer() == 30 &&
          grant->Remove(subject, 1) && outer() == 4,
          "live player promotion grants reach district damage");
    city.prevent_melee = 0;
    PlayerBuildingProduction buildings;
    buildings.urban_defenses = 400;
    w.wall_effects[1].buildings = &buildings;
    check(outer() == 4, "urban defense suppresses support");
    w.religions = &f.religions;
    f.religions.religions.Edit() = {{3, 0, from}};
    f.grants.State(0).religion.ChangeEnableWallAttackWholeGameSameReligion(1);
    city.faith.majority = 3;
    check(outer() == 30, "matching religion override");
    f.wall = 100;
    f.garrison = 180;
    f.a.unit.health.no_reduction_for_damage = true;
    f.a.unit.health.damage = 80;
    d.garrison_reduction_percent = 100;
    check(w.GenerateMeleeCombatResults(&r, nullptr) && r.attack.damage_to == 19 &&
          r.attack.final_damage_to == 99 && r.defense.final_damage_to == 210 && r.advances &&
          r.attack.xp == 10 && r.defense_type == TurnDistrict::garrison && r.defense.final_outer == 130,
          "equal excess damage leaves the attacker alive");
    f.a.unit.health.damage = 81;
    w.GenerateMeleeUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.final_damage_to == 111 && r.defense.damage_to == 19 && r.defense.final_damage_to == 199 &&
          !r.advances && r.attack.xp == 3, "greater attacker excess saves garrison");
    f.a.unit.health.damage = 0;
    f.a.move.ranged_combat = f.a.move.bombard_combat = 20;
    check(CanCapture(f.a.actor, d), "equal strength permits capture");
    f.a.move.ranged_combat++;
    check(!CanCapture(f.a.actor, d), "stronger ranged excludes capture");
    f.a.move.ranged_combat--;
    f.a.move.bombard_combat++;
    check(!CanCapture(f.a.actor, d), "stronger bombard excludes capture");
    f.a.move.bombard_combat--;
    f.a.move.domain = 0;
    f.a.unit.health.major = false;
    w.GenerateMeleeUnitVsDistrictCombatResults(r, nullptr);
    check(!r.advances && r.attack.xp == 10, "non-major naval city restriction");
    f.damage.city_center = false;
    w.GenerateMeleeUnitVsDistrictCombatResults(r, nullptr);
    check(r.advances && r.attack.xp == 3 && !d.HasMaxDamage(), "non-center defeat earns ordinary XP");
    f.garrison = 200;
    check(d.HasMaxDamage(), "live garrison exhausted");
    f.a.move.attacks_remaining = 0;
    check(!w.TestAttackInto(f.a.actor, center) && f.gameplay.calls == 604,
          "exhausted attacker rejected without a draw");
    f.a.move.attacks_remaining = 1;
    f.a.move.domain = 2;
    f.site.defensible = false;
    check(!w.TestAttackInto(f.a.actor, center) && !w.AttackInto(f.a.actor, center) &&
          w.CalculateDamage(r, TurnDistrict::outer, &f.gameplay) == 0 && f.gameplay.calls == 604,
          "undefended plot and invalid damage request leave RNG untouched");
}

void district_resolution() {
    Siege f;
    auto r = f.result();
    f.garrison = 199;
    f.processor.players[0].major = f.a.unit.health.major = false;
    r.attack.damage_to = 8;
    r.defense.damage_to = 15;
    r.advances = true;
    constexpr Hash escort = 33;
    f.a.player.units[escort] = f.a.move;
    f.a.group.formation.members.push_back(escort);
    f.combat_world.ResolveMeleeUnitVsDistrictCombat(r);
    check(f.garrison == 199 && f.a.unit.health.damage == 8 && f.a.move.remaining_q8 == 256 &&
          f.a.player.units.at(escort).remaining_q8 == 256 && f.a.unit.operations.location == approach,
          "non-major one HP floor prevents capture but charges the whole formation");
    Siege defeat;
    r = defeat.result();
    r.attack.damage_to = 100;
    r.defense.damage_to = 210;
    defeat.combat_world.ResolveMeleeCombat(r);
    check(defeat.garrison == 200 && defeat.kills == std::vector<Id>{1} &&
          defeat.stages == std::vector<Stage>{Stage::attacker_defeated, Stage::attacker_death_notice},
          "dead attacker cannot capture");
    Siege field;
    const auto old = field.create().key;
    field.damage.city_center = field.site.city_center = false;
    field.conquest.pillage = [&](District& district) {
        check(district.HasMaxDamage() && !field.a.orders.operations.IsDelayedDeath(), "pillaging garrison");
        district.damage.pillaged = field.site.pillaged = true;
        field.site.defensible = false;
    };
    r = field.result();
    r.location = Initialization::invalid;
    r.advances = true;
    r.defense.damage_to = 200;
    r.attack.damage_to = 12;
    field.combat_world.ResolveMeleeUnitVsDistrictCombat(r);
    check(field.transfers.Find(old) && field.damage.pillaged && field.a.orders.operations.location == center &&
          field.a.move.remaining_q8 == 256 && !field.a.unit.operations.needs_movement_completion,
          "fallback plot and ordinary non-center formation advance");
}

void garrisons() {
    Siege f;
    auto& c = f.conquest;
    auto& d = f.district;
    auto& source = f.grants.State(1);
    const WorkerCityID key{1, 65};
    std::vector<Hash> seen;
    Fighter one{source, 1, 1, center, f.promotions, f};
    Fighter two{source, 1, 2, center, f.promotions, f};
    Fighter three{source, 1, 3, center, f.promotions, f};
    Fighter four{source, 1, 4, center, f.promotions, f};
    for (auto* fighter : {&one, &two, &three, &four}) {
        const auto id = fighter->unit.id;
        const Id layer = id == 4 ? 1 : id == 3 ? 3 : 0;
        fighter->move.layer = fighter->unit.layer = layer;
        f.grants.occupants.AddUnit({PlayerTypes(1), id, ComponentID::UNIT}, center, layer, f.grid);
    }
    f.grants.occupants.AddUnit({PlayerTypes(enemy), defender, ComponentID::UNIT}, center, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(1), 81, ComponentID::UNIT}, center, 0, f.grid);
    two.move.religious_strength = 40;
    two.move.religion = 9;
    f.combat_world.actor = [&](const Unit& u) -> Actor& {
        for (auto* fighter : {&one, &two, &three, &four}) if (&fighter->move == &u) return fighter->actor;
        throw std::runtime_error("unexpected garrison");
    };
    c.try_capture = [&](Actor& other, Actor* a, PlotCoord p, std::optional<WorkerCityID> city) {
        check(a == &f.a.actor && p == center && city == key, "garrison capture context");
        seen.push_back(other.orders.context.unit_id);
        return &other != &two.actor;
    };
    c.death_notice = [&](Actor& victim, Actor*, PlotCoord) {
        check(&victim == &two.actor && victim.orders.operations.IsDelayedDeath(), "delayed garrison death");
        seen.push_back(10);
    };
    f.moves.captures.impact = [&](Id winner, Id religion, PlotCoord p, Id player, bool killed) {
        check(winner == -1 && religion == 9 && p == center && player == 0 && killed, "religious garrison death");
        seen.push_back(11);
    };
    c.KillCaptureGarrisonUnits(f.combat_world, d, 0, &f.a.actor, key);
    check(seen == std::vector<Hash>{2, 10, 11, 1, 3, 4} && f.kills == std::vector<Id>{-1},
          "reverse snapshots and layer order");
    c.KillCaptureGarrisonUnits(f.combat_world, d, 0, &f.a.actor, key, 0);
    check(seen.back() == 1 && seen.size() == 7, "repeat scan uses live layer");
}

void conquest_buildings() {
    Siege f;
    auto& city = f.create();
    auto& c = f.conquest;
    auto& d = f.district;
    const Id plot = f.grid.GetPlotIndex(center);
    c.buildings = {{100}, {0, 10, true}, {0, 80}, {0, 0, false, true}, {0, 80, false, false, false}, {0, 40}};
    city.buildings.entries.resize(6);
    city.queue.buildings_q8.resize(6);
    for (Id i = 0; i < 6; ++i) city.buildings.SetBuildingLocation(i, i == 0 || i == 5 ? plot + 1 : plot);
    std::vector<Id> removed;
    c.remove_building = [&](auto&, Id i) { removed.push_back(i); };
    c.RemoveDefensiveBuildings(city, d);
    c.DestroyBuildingsOnCapture(city, d);
    check(removed.empty() && !city.buildings.IsPillaged(2), "definition gates");
    d.capture_removes_defenses = d.capture_removes_buildings = true;
    c.RemoveDefensiveBuildings(city, d);
    c.DestroyBuildingsOnCapture(city, d);
    check(removed == std::vector<Id>{0, 1} && !city.buildings.HasBuilding(0) && !city.buildings.HasBuilding(1) &&
          city.buildings.IsPillaged(2) && !city.buildings.IsPillaged(3) && !city.buildings.IsPillaged(4) &&
          !city.buildings.IsPillaged(5), "walls anywhere, palace, local pillage, wonders and exclusions");
}

void conquest_upgrades() {
    for (Id rank : {-1, 0, 1, 2}) {
        for (Id count : {-1, 0, 1, 2}) {
            Siege f;
            f.create();
            GameCore::Player::Congress congress;
            GameCore::Player::Stats stats{f.grants.State(0).treasury, congress};
            CityTraining live{f.grants, stats, 0, 42, center};
            PlayerUnitProduction player;
            UnitTraining training{{}, player, nullptr};
            training.creation = &live;
            auto& upgrade = f.conquest.formations[0];
            upgrade.upgrades = count;
            upgrade.training = &training;
            upgrade.air_slots = [count](const Actor&) { return count == 2 ? 1 : 0; };
            f.a.unit.military_formation = rank;
            check(upgrade.IsUpgradeMilitaryFormationOnCityConquest() == (count > 0) &&
                  GetMilitaryFormation(f.a.actor) == rank, "positive upgrade count and live rank");
            std::string events;
            f.conquest.after_transfer = [&](Id, auto& city) {
                check(CityTransfer::GetOwnerBeforeOccupation(city) == 0, "previous owner not yet restored");
                events += 't';
            };
            live.formation_signal = [&](const auto& u) {
                check(u.id == invader && u.military_formation == rank + 1, "new rank before report");
                events += 'f';
            };
            f.conquest.Capture(f.combat_world, f.district, 0, &f.a.actor);
            const bool upgraded = count == 1 && (rank == 0 || rank == 1);
            check(events == (upgraded ? "tf" : "t") && GetMilitaryFormation(f.a.actor) == rank + upgraded,
                  "training gates a single rank after conquest");
        }
    }
    Siege field;
    auto& city = field.create();
    field.damage.city_center = field.site.city_center = false;
    std::array<ZoningDefinition, 1> types{};
    GameCore::Player::Districts player{types, {20}};
    PlotYield::DistrictState state{0, true};
    DistrictWork work{state, field.grid.GetPlotIndex(center), 10, &field.damage};
    GameCore::City::Districts manager{player, field.tiles, {&work}};
    city.queue.effects.districts = &manager;
    city.queue.districts_q8.resize(1);
    city.queue.zoning_plots.resize(1, -1);
    check(field.conquest.Capture(field.combat_world, field.district, 0, nullptr) == &field.district &&
          field.damage.pillaged && state.pillaged && city.queue.GetZoningPlot(0) == work.plot,
          "unitless capture pillages live district and starts repair");
}

void conquest_decisions() {
    for (Id kind : {0, 1, 2, 3, 4}) {
        Siege f;
        auto& city = f.create();
        const auto key = city.key;
        auto& c = f.conquest;
        Simulation::Components::Context hero_context;
        Simulation::Components::Game parent{hero_context, {}};
        GameCore::Game::HeroesManager heroes{f.transfers.pressure};
        heroes.enabled = kind != 2;
        heroes.classes[0] = {};
        heroes.world = &f.transfers;
        heroes.Initialize(&parent);
        heroes.valid = {false};
        f.config.slots[0].team = kind == 3 ? 7 : 0;
        f.game.player_to_index[0] = 0;
        Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
        Modifiers::Collections::Roster roster;
        roster.team_objects = &objects;
        auto collection = roster.Factory(1, "COLLECTION_TEAM_CAPTURED_CITIES")->create(
            Modifiers::Events::MakeObject(objects, 7));
        Modifiers::Objects captured;
        collection->GetOnItemsAddedOrRemoved().Subscribe([&](const auto& subject, bool added) {
            check(added, "team capture is add only");
            captured.push_back(subject);
        });
        Id announced = 0;
        f.game.GetSignals().city_conquered.Subscribe([&](Id from, const auto* gained) {
            check(from == 1 && gained->GetOwner() == 0 && f.transfers.Find(gained->key) == gained &&
                  f.transfers.state(*gained).activation.GetJustConqueredFrom() == -1,
                  "live conquest signal precedes disposition");
            ++announced;
        });
        if (kind == 0) {
            f.processor.players[0].major = false;
            f.processor.players[0].human = false;
            c.disposition = [](auto&) -> Id {
                throw std::runtime_error("nonmajor captors bypass disposition");
            };
        }
        if (kind == 1) {
            f.transfers.SetOccupied(city, true);
            city.identity.original_owner = 0;
            CityTransfer::SetOwnerBeforeOccupation(city, 0);
        }
        c.keep_all = kind == 2;
        bool occupied = false;
        f.transfers.effects.signal = [&](auto step, auto&, Id) {
            if (step == CityTransfer::Step::occupied) occupied = true;
        };
        if (kind >= 3) f.processor.players[0].human = false;
        if (kind == 4) {
            f.processor.players[0].active = true;
            c.disposition = [](auto& city) {
                check(city.key.owner == 0, "external disposition sees transferred city");
                return 2; // Keep
            };
        }
        check(c.Capture(f.combat_world, f.district, 0, &f.a.actor) == (kind ? &f.district : nullptr),
              "capture returns the surviving district");
        check(!f.transfers.Find(key) && announced == (kind != 0), "only a transferred city signals conquest");
        check(captured.size() == (kind != 0 && kind != 3), "only transfers to team zero stream");
        check(heroes.valid[0] == (kind != 0 && kind != 2), "active Heroes refreshes after conquest");
        if (!kind) {
            check(f.game.players[0].city_order.empty(), "non-major destroys city");
            continue;
        }
        auto* gained = f.transfers.Find(*f.cities.plots.at(f.grid.GetPlotIndex(center)).purchased);
        if (!captured.empty())
            check(captured.front() == objects.MakeObject(gained), "stream receives the replacement city object");
        check(gained && f.transfers.state(*gained).activation.GetJustConqueredFrom() == (kind == 3 ? 1 : -1)
              && occupied == (kind == 2 || kind == 4), "recapture, keep-all or external decision");
    }
    for (Id directive : {0, 1, 2, 3, 4}) {
        Siege f;
        f.create();
        f.processor.players[0].human = false;
        f.processor.players[0].active = true;
        GameCore::Player::Diplomacy relations;
        relations.at_war[1] = true;
        f.transfers.diplomacy[0].relations = &relations;
        f.conquest.disposition = [&](auto&) { return directive; };
        bool assigned = false;
        f.conquest.assign_defender = [&](auto& city, Actor& defender) {
            check(city.key.owner == 0 && &defender == &f.a.actor, "retained city defender");
            assigned = true;
        };
        Id current = -1;
        f.conquest.center_district = [&](auto& city) {
            current = city.key.owner;
            if (directive == 4)
                check(f.transfers.state(city).activation.GetJustConqueredFrom() == 1, "invalid decision stays pending");
            return &f.district;
        };
        const auto* district = f.conquest.Capture(f.combat_world, f.district, 0, &f.a.actor);
        check(current == (directive < 2 ? 1 : directive == 3 ? -1 : 0) &&
              (district == nullptr) == (directive == 3) && assigned == (directive == 2),
              "resolve center again after liberation, Keep, Raze or unsupported disposal");
    }
    Siege f;
    auto r = f.result();
    f.combat_world.GenerateMeleeUnitVsDistrictCombatResults(r, nullptr);
    GameCore::Player::Diplomacy a, d;
    War war{[&](Id owner, Id) { return CityRangeAttack::Weariness{owner ? d : a, 0}; }};
    f.target.owner = f.site.owner = 0;
    war.ApplyWarWeariness(r, f.placement);
    check(a.weariness[1] == 16 && d.weariness[0] == 32, "saved district opponent and live captured plot");
}

void archive() {
    for (auto initial : {0, 90}) {
        Fixture f;
        auto& a = f.a;
        auto& d = f.d;
        d.unit.health.damage = initial;
        GameCore::Game::Capabilities::Manager caps;
        caps.Initialize(Capabilities::Rules{{History::capability, History::subscription_capability}});
        f.game.capability_manager = &caps;
        f.config.eras = {{GameCore::Utilities::MakeHash("ERA_ANCIENT"), 0}};
        f.config.start_era = f.config.eras[0].type;
        f.config.slots[0].level = Initialization::major;
        f.game.SetCurrentGameTurn(1);
        for (Id id : {0, enemy}) {
            f.game.players[id].id = id;
            f.game.players[id].era = 0;
            f.game.player_to_index[id] = id == 0 ? 0 : 1;
        }
        GameCore::Game::GreatPeople people;
        Score::Eras scores;
        GameCore::Game::Eras ages{f.game, people, f.techs, f.culture, scores};
        ages.Reset();
        people.current_era = 0;
        GameCore::Map::Improvement::Builder builder{f.cities, f.tiles};
        Wonders::World terrain{builder};
        TrainingDistricts districts{f.grid, {}};
        TeleportOperations::World lookup{terrain, districts};
        GameCore::Game::DiplomaticRelations relations{64};
        Requirements::RelationQueries queries{relations, f.processor.turn, {}, {}};
        GameCore::Game::History::Manager records{ages, lookup, queries};
        for (Hash type : {0xba979044u, 0x4f0a785eu, 0xa70fb69du, 0xb4184046u, 0x921f308fu, 0x37e51378u})
            records.definitions[type].era_score = 0;
        GameCore::Game::History::CombatOccurredMomentDispatcher dispatcher{records};
        dispatcher.Initialize();
        std::ostringstream history_before, history_after;
        history_before << records;
        // Both before-map records have Grass, Forest and a southwest crossing on 546.
        const RangedOperations::PlotDefense defense{{0}, {0, 0, 0, 3}};
        f.combat_world.plot_defense = &defense;
        f.tiles.plots.at(546).terrain = 0;
        f.tiles.plots.at(546).feature = 3;
        f.terrain.at(546).river_crossings = 56;
        f.terrain.at(501).river_crossings = 3;
        ops::Request request;
        check(GameCore::Unit::Operations::MoveTo::MakeRequest(f.registry, to, request), "coordinate request");
        request.parameters->modifiers = 16;
        std::ostringstream body, before, after;
        UnitOperations::Codec{f.registry}.PutInBufferBody(body, {0, attacker, request, ops::InsertMode::use_request});
        check(body.str().size() == 40 && fingerprint(body.str()) == 0x2360d4ae439818e7ull, "archive order");
        f.gameplay.Write(before);
        check(a.orders.Execute(request) == ops::Result::continued, "queued Move To");
        f.gameplay.Write(after);
        // Native action captures d8c81c9 and 1f58ce70. History starts at 902310
        // before either order and at 902346 or 902250 respectively afterward.
        history_after << records;
        check(history_before.str().size() == 12 && fingerprint(history_before.str()) == 0x3eeeb81ad2acd5f7ull &&
              history_after.str().size() == 89 && fingerprint(history_after.str()) == 0x860eb0997c32f537ull,
              "archived result history before and after Move To");
        check(fingerprint(before.str()) == 0x7ac305647ebf7ec3ull &&
              fingerprint(after.str()) == 0xccfccfab559a3856ull, "archive RNG states");
        check(f.gameplay.seed == 0x327884b0 && f.gameplay.calls == 603, "gameplay seed and count");
        check(a.unit.health.damage == (initial ? 25 : 36) && d.unit.health.damage == (initial ? 100 : 18),
              "archive damage");
        check(a.xp.points == (initial ? 5 : 4) && !d.xp.points, "archive experience");
        check(a.orders.operations.queue.empty() && !a.move.attacks_remaining && !a.move.remaining_q8 &&
              a.group.formation.has_moved && !a.group.formation.remaining_q8, "archive exhaustion");
        const auto destination = initial ? to : from;
        check(a.orders.operations.location == destination && a.group.location == destination &&
              d.orders.operations.location == (initial ? Initialization::invalid : to) &&
              d.orders.operations.IsDelayedDeath() == bool(initial), "archive positions and death");
        check(f.hits == std::vector<Id>{enemy, 0} && f.joint == f.hits, "defender before attacker");
        std::vector<Stage> expected{Stage::propose, Stage::forget};
        if (initial) expected.insert(expected.end(), {Stage::defeated, Stage::propose_melee,
            Stage::death_notice, Stage::forget_melee, Stage::kill_points});
        else expected.push_back(Stage::multiplayer_notice);
        expected.insert(expected.end(), {Stage::post_combat, Stage::weariness, Stage::stats,
                                         Stage::game_signal, Stage::player_signal});
        check(f.stages == expected, "effect order");
    }
}

void legality() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a.actor;
    check(!a.IsCannotAttack() && a.CanAttack() && !a.IsSuicide() && !a.GetPostCombatHeal(),
          "unit combat fields");
    check(w.TestAttackInto(a, to) && w.TestAttackInto(a, to.x, to.y) &&
          w.TestAttackInto(a, f.grid.GetPlot(to)) && f.moves.test_target_attack(f.a.orders, *f.grid.GetPlot(to)),
          "coordinate, plot and Move To tests");
    bool flag = true;
    check(!w.TestAttackInto(a, nullptr) && !w.AttackInto(a, nullptr, &flag) &&
          !w.AttackInto(a, from, &flag) && flag, "missing plot or opponent preserves output");
    a.cannot_attack = true;
    check(a.IsCannotAttack() && !a.CanAttack() && !w.TestAttackInto(a, to), "unit prohibition");
    a.cannot_attack = false;
    f.a.move.combat = 0;
    check(!a.CanAttack(), "noncombat actor");
    f.a.move.religious_strength = 10;
    check(a.CanAttack(), "religious exception");
    f.a.move.religious_strength = 0;
    f.a.move.combat = 20;
    f.a.move.attacks_remaining = 0;
    check(!w.TestAttackInto(a, to), "exhausted attacks");
    f.a.move.attacks_remaining = 1;
    auto validate = f.moves.validate;
    f.moves.placement_rules = nullptr;
    f.moves.validate = [](const auto&, auto, Hash flags, auto* out, Id range, auto filter) {
        check(flags == 1 && !out && range == INT32_MAX && !filter, "attack validation arguments");
        return 2;
    };
    check(!w.TestAttackInto(a, to), "alternate placement rejected");
    f.moves.validate = validate;
    f.moves.BindPlacement(f.placement);
    f.d.move.domain = 1;
    check(!w.TestAttackInto(a, to), "air target excluded");
    f.terrain[f.grid.GetPlotIndex(to)].district = Simulation::Movement::PlacementDistrict{enemy, 0, true};
    check(IsEnemyDefensibleDistrict(f.placement, to, 0) && !IsEnemyDefensibleDistrict(f.placement, to, -1) &&
          !IsEnemyDefensibleDistrict(f.placement, Initialization::invalid, 0) &&
          w.TestAttackInto(a, to), "defensible district takes priority");
    f.terrain[f.grid.GetPlotIndex(to)].district.reset();
    f.d.move.domain = 2;
    std::ranges::fill(f.placement.relations.war_types, -1);
    check(!w.TestAttackInto(a, to) && !w.AttackInto(a, to.x, to.y) && f.hits.empty() &&
          f.gameplay.calls == 601, "peace rejects without drawing or applying damage");
}

void selection() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a.move;
    auto& d = f.d.move;
    auto& p = f.placement;
    a.religion = 2;
    d.religion = 3;
    a.religious_strength = d.religious_strength = 50;
    d.combat = 0;
    Unit stronger = d;
    stronger.religious_strength = 60;
    check(IsBetterReligiousDefenderThan(&stronger, &d, &a) &&
          !IsBetterReligiousDefenderThan(&d, &stronger, &a) &&
          !IsBetterReligiousDefenderThan(&d, &d, &a) &&
          !IsBetterReligiousDefenderThan(&a, nullptr, &a) &&
          IsBetterReligiousDefenderThan(nullptr, nullptr, nullptr), "religion, strength and tie");
    const Unit* list[]{nullptr, &a, &d, &stronger};
    check(w.GetBestReligiousDefender(p, list, -1, 0, &a, 8) == &stronger &&
          !w.GetBestReligiousDefender(p, list, 4, 0, &a, 8) &&
          !w.GetBestReligiousDefender(p, list, enemy, 0, &a, 0), "ordered filters");
    stronger.remaining_q8 = 0;
    check(w.GetBestReligiousDefender(p, list, enemy, 0, &a, 12) == &d &&
          w.GetBestReligiousDefender(p, to, -1, 0, &a, 8) == &d &&
          w.TestAttackInto(f.a.actor, to), "mobile defender and actor layer");
    w.other_attack = [](Actor&, PlotCoord, Type t, bool*) { return t == Type::religious; };
    check(w.AttackInto(f.a.actor, to), "religious resolution delegated");
    d.religion = a.religion;
    check(!w.AttackInto(f.a.actor, to), "same religion has no religious defender");
    const Id layers[]{0, 3};
    check(GetDefenderCount(p, to, -1, true, layers) == 1 && !GetDefenderCount(p, to, -1, false, layers),
          "optional religious count");
    d.combat = 20;
    f.grants.occupants.AddUnit({PlayerTypes(0), attacker, ComponentID::UNIT}, to, 3, f.grid);
    check(GetDefenderCount(p, to, enemy, false, layers) == 2, "no owner filter across layers");
    f.d.orders.operations.delayed_death = true;
    check(GetDefenderCount(p, to, 0, true, layers) == 1 &&
          !GetDefenderCount(p, Initialization::invalid, 0, true, layers), "absent, delayed and invalid");
}

struct Theology : Fixture {
    GameCore::XP2::Unit::Commands::Manager commands;
    ReligiousActions::Rules actions{lifetime, *this, commands};
    ReligiousCombat theology{actions};
    GameCore::City::Religion* affected[1]{&city.faith};

    Theology() {
        // The inherited religion manager borrows map. Use the combat geometry.
        map = grid;
        p = map.GetPlot(6, 6);
        combat_world.religious = &theology;
        combat_world.layers = {0, 3};
        placement.layer = 3;
        std::ranges::fill(placement.relations.war_types, -1);
        for (auto* fighter : {&a, &d}) {
            auto& mover = fighter->move;
            auto& unit = fighter->unit;
            config.slots[unit.owner].level = Initialization::major;
            unit.health.major = true;
            unit.health.barbarian = false;
            unit.health.formation_class = Combat::FormationClass::civilian;
            mover.combat = unit.health.combat = 0;
            mover.religious_strength = 100;
            mover.religion = unit.owner == 0 ? 1 : 2;
            mover.layer = unit.layer = 3;
            const auto location = unit.operations.location;
            grants.occupants.RemoveUnit({PlayerTypes(unit.owner), unit.id, ComponentID::UNIT}, location, 0);
            --grants.layer_zero_counts[grid.GetPlotIndex(location)];
            grants.occupants.AddUnit({PlayerTypes(unit.owner), unit.id, ComponentID::UNIT}, location, 3, grid);
        }
        moves.ordinary.remove = [&](auto& m, auto location) {
            grants.occupants.RemoveUnit({PlayerTypes(m.unit.owner), m.context.unit_id, ComponentID::UNIT}, location, 3);
        };
        moves.ordinary.add = [&](auto& m, auto location) {
            grants.occupants.AddUnit({PlayerTypes(m.unit.owner), m.context.unit_id, ComponentID::UNIT}, location, 3, grid);
        };
        religions.religions.Edit() = {{1, 0, from}, {2, enemy, to}};
        city.city.population = 3;
        city.view.location = city.identity.location = to;
        city.faith.Initialize(city.view);
        city.faith.majority = 2;
        city.faith.entries = {{GameCore::ReligionTypes(2), 3, 300, false}};
        religions.ever_alive_cities = affected;
    }
};

void religious_bonuses() {
    Theology f;
    auto& rules = f.theology;
    auto& placement = f.placement;
    auto* plot = f.grid.GetPlot(to);
    const auto& layers = f.combat_world.layers;
    auto& owned = f.cities.plots.at(plot->index);
    owned.purchased = f.city.key;
    owned.owner = 0;
    f.city.faith.ChangeReligiousCombatBonus(-3);
    f.a.unit.health.ChangeFriendlyTerritoryCombatMod(4);
    check(rules.GetTerritoryBonus(f.d.actor, plot, Type::religious) == -3 * 256 &&
          rules.GetTerritoryBonus(f.a.actor, plot, Type::religious) == 4 * 256 &&
          !rules.GetTerritoryBonus(f.a.actor, plot, Type::air) &&
          !rules.GetTerritoryBonus(f.d.actor, nullptr, Type::religious), "ownership and majority independent");
    check(!rules.GetReligiousTerrainBonus(placement, plot, {}) &&
          !rules.GetReligiousTerrainBonus(placement, nullptr, layers) &&
          rules.GetReligiousTerrainBonus(placement, plot, layers) == 15, "holy city replaces five with fifteen");
    f.city.view.location = from;
    check(rules.GetReligiousTerrainBonus(placement, plot, layers) == 5, "ordinary following city");
    rules.holy_city_districts = {3, 8};
    GameCore::City::Religion foreign;
    foreign.majority = 1;
    rules.district = [&](PlotCoord pos) -> std::optional<ReligiousCombat::Site> {
        if (pos == to) return ReligiousCombat::Site{8, f.city.faith, 3};
        if (pos == f.grid.GetAdjacentPlotLocation(to, 0)) return ReligiousCombat::Site{8, f.city.faith, 7};
        if (pos == f.grid.GetAdjacentPlotLocation(to, 1)) return ReligiousCombat::Site{3, f.city.faith, 20};
        if (pos == f.grid.GetAdjacentPlotLocation(to, 2)) return ReligiousCombat::Site{8, foreign, 40};
        return {};
    };
    check(rules.GetReligiousTerrainBonus(placement, plot, layers) == 12, "best eligible faith, last district type");
    auto& player = f.grants.State(0).religion;
    player.Values().strength_by_religion.clear();
    player.Values().strength_by_religion.push_back(0);
    player.Values().strength_by_religion.push_back(-2);
    player.Values().strength_by_religion.push_back(9);
    check(!rules.GetPlayerReligionSpecificReligionCombatBonus(f.a.move, Type::religious), "negative ignored");
    rules.religion_index = [](Id type) { return type + 1; };
    check(rules.GetPlayerReligionSpecificReligionCombatBonus(f.a.move, Type::religious) == 9 * 256 &&
          !rules.GetPlayerReligionSpecificReligionCombatBonus(f.a.move, Type::melee), "resolved player religion index");
    auto& flank = f.d.player.units[99];
    auto& support = f.a.player.units[98];
    flank.owner = enemy;
    flank.religion = 1;
    support.owner = 0;
    support.religion = 2;
    f.grants.occupants.AddUnit({PlayerTypes(enemy), 99, ComponentID::UNIT}, from, 3, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(0), 98, ComponentID::UNIT}, from, 3, f.grid);
    f.a.unit.health.flanking_percent = 33;
    f.d.unit.health.support_percent = -33;
    check(GetReligiousFlankingBonus(placement, f.a.actor, plot) == 680 &&
          !GetReligiousFlankingBonus(placement, f.a.actor, nullptr) &&
          GetReligiousSupportBonus(placement, f.d.actor) == 344, "cross-owner adjacency and Q8 percentage");
    auto r = f.result();
    check(f.combat_world.GenerateReligiousUnitVsUnitCombatResults(r, nullptr) &&
          r.attack.strength.modifier_q8 == 15 * 256 && r.defense.strength.modifier_q8 == 10 * 256,
          "territory, city terrain, support, flank, player and AsInt storage");
    f.grants.occupants.AddUnit({PlayerTypes(0), attacker, ComponentID::UNIT}, to, 0, f.grid);
    check(rules.GetReligiousTerrainBonus(placement, plot, layers) == 40, "first positive strength in layer order");
    f.a.move.religion = -1;
    check(rules.GetReligiousTerrainBonus(placement, plot, layers) == 12, "empty religion skips to next layer");
}

void religious_generation() {
    Theology f;
    auto r = f.result();
    auto& world = f.combat_world;
    GameCore::Combat::Results empty;
    check(!world.GenerateReligiousCombatResults(nullptr, &f.gameplay) &&
          !world.GenerateReligiousCombatResults(&empty, &f.gameplay) && f.stages.empty(), "missing pair");
    world.ResolveReligiousCombat(empty);
    check(f.hits.empty(), "ignore other versus types");
    check(world.GenerateReligiousCombatResults(&r, nullptr) && r.type == Type::religious &&
          r.attack.strength.base_q8 == 100 * 256 && r.defense.strength.base_q8 == 100 * 256 &&
          r.retaliates && r.advances && !r.defense.xp && !r.attack.xp &&
          r.attack.damage_to == 30 && r.defense.damage_to == 30 && f.gameplay.calls == 601, "average exchange");
    f.d.move.embarked = true;
    world.modifiers = [](const GameCore::Combat::Results&) {
        Combat::MeleeContext extra;
        extra.coastal_land = extra.river_crossing = true;
        extra.plot_defense = 15;
        extra.other_defense_q8 = 6 * 256;
        return extra;
    };
    check(world.GenerateReligiousUnitVsUnitCombatResults(r, nullptr, false) &&
          !r.defense.strength.modifier_q8 && r.attack.damage_to == 30, "embarked preview still retaliates");
    check(world.GenerateReligiousUnitVsUnitCombatResults(r, nullptr, true) &&
          r.defense.strength.modifier_q8 == 6 * 256 && r.attack.damage_to > 30, "execution uses proposal only");
    world.modifiers = {};
    GameCore::Combat::Results actual;
    check(world.GenerateCombatResults(Type::religious, &f.a.actor, &f.d.actor, actual) &&
          actual.defense.damage_to == 24 && actual.attack.damage_to == 26 &&
          f.gameplay.calls == 603 && f.gameplay.seed == 0x327884b0, "defender first, both draws even embarked");
    f.a.unit.health.no_reduction_for_damage = f.d.unit.health.no_reduction_for_damage = true;
    f.a.unit.health.damage = 90;
    f.d.unit.health.damage = 70;
    f.d.unit.health.max_damage = 80;
    f.grants.occupants.AddUnit({PlayerTypes(0), attacker, ComponentID::UNIT}, to, 0, f.grid);
    check(world.GenerateCombatResults(r, nullptr) && r.attack.final_damage_to == 99 &&
          r.attack.damage_to == 9 && r.defense.final_damage_to == 100 && !r.advances,
          "excess tie preserves attacker, second religious unit blocks advance");
    f.a.unit.health.damage = 91;
    check(world.GenerateCombatResults(r, nullptr) && r.defense.final_damage_to == 79 &&
          r.defense.damage_to == 9 && r.attack.final_damage_to == 121, "less excess saves defender");
    f.a.actor.retreat_when_killed = true;
    world.find_retreat = [](Actor&, bool probe) { return probe ? from : Initialization::invalid; };
    check(world.GenerateCombatResults(r, nullptr) && r.attack.GetFlag(0) && r.attack.damage_to == 8 &&
          r.attack.final_damage_to == 99 && f.gameplay.calls == 603, "shared retreat after religious exchange");
}

void religious_resolution() {
    Theology f;
    auto& world = f.combat_world;
    auto r = f.result();
    r.type = Type::religious;
    r.advances = true;
    r.attack.damage_to = 16;
    r.defense.damage_to = 7;
    r.location = Initialization::invalid;
    f.a.move.can_heal_after_action = true;
    f.a.player.units[8] = f.a.move;
    f.a.group.formation.members.push_back(8);
    f.a.group.find = [&](Hash id) -> GameCore::Unit::Operations::Manager* { return id == attacker ? &f.a.orders : nullptr; };
    world.ResolveReligiousUnitVsUnitCombat(r);
    check(f.hits == std::vector<Id>{enemy, 0} && f.a.unit.health.damage == 16 && f.d.unit.health.damage == 7 &&
          f.stages == std::vector{Stage::multiplayer_notice} && f.joint.empty(), "fallback and damage order");
    check(f.a.move.remaining_q8 == 256 && f.a.player.units[8].remaining_q8 == 256 &&
          f.a.unit.operations.location == from && f.a.unit.health.eligible_to_heal, "rival blocks whole formation");
    f.d.move.religious_strength = 0;
    r.advances = false;
    world.ResolveReligiousCombat(r);
    check(f.hits.size() == 2 && !f.a.move.remaining_q8, "nonreligious defender skips damage only");

    Theology advance;
    auto victory = advance.result();
    victory.type = Type::religious;
    victory.advances = true;
    victory.defense.damage_to = 100;
    advance.d.unit.religion.SetRelicUponDeath(Id(Relics::governor));
    advance.combat_world.ResolveReligiousCombat(victory);
    check(advance.a.group.location == to && advance.a.move.remaining_q8 == 256 &&
          !advance.a.unit.operations.needs_movement_completion &&
          advance.stages == std::vector{Stage::defeated, Stage::death_notice},
          "ordinary placement completes movement and ignores a physical relic source");

    Theology lost;
    auto defeat = lost.result();
    defeat.type = Type::religious;
    defeat.attack.damage_to = 100;
    defeat.defense.damage_to = 1;
    lost.a.unit.religion.SetRelicUponDeath(Relics::martyred_apostle);
    lost.combat_world.ResolveReligiousCombat(defeat);
    check(lost.kills == std::vector<Id>{enemy} && lost.a.move.remaining_q8 == 512 &&
          lost.stages == std::vector{Stage::create_relic, Stage::attacker_defeated, Stage::attacker_death_notice},
          "dead attacker skips movement and reports martyr first");
    lost.city.faith.entries = {{GameCore::ReligionTypes(1), 3, 300, false}};
    lost.city.faith.majority = 1;
    lost.combat_world.AwardPostCombatEffects(defeat);
    check(lost.city.faith.entries[0].m_xPressure.raw == 50 * 256 && lost.city.faith.entries[1].m_xPressure.raw == 250 * 256 &&
          lost.city.faith.majority == 2, "defender victory spreads own religion");
}

void religious_pressure() {
    Theology f;
    auto r = f.result();
    f.a.move.religion = -1;
    f.d.move.religious_strength = 0;
    f.d.unit.health.damage = 100;
    f.combat_world.AwardPostCombatEffects(r);
    check(f.city.faith.entries.size() == 1, "physical victory needs an enabling effect");
    f.a.unit.religion.AddLandVictorySpread();
    f.config.slots[enemy].level = Initialization::barbarian;
    f.combat_world.AwardPostCombatEffects(r);
    check(f.city.faith.entries.size() == 1, "barbarian death excluded");
    f.config.slots[enemy].level = Simulation::Religion::minor_level;
    f.combat_world.AwardPostCombatEffects(r);
    check(f.city.faith.majority == 1 && f.city.faith.entries[1].m_xPressure.raw == 250 * 256,
          "minor defeat and fallback to founded religion");
    auto& rows = f.religions.religions.Edit();
    rows.erase(rows.begin());
    f.combat_world.AwardPostCombatEffects(r);
    check(f.city.faith.entries.back().m_eReligion == GameCore::ReligionTypes(1) && f.city.faith.entries.back().m_xPressure.raw == 500 * 256,
          "fallback to majority when no founded religion");
}

void religious_order() {
    Theology f;
    auto& w = f.combat_world;
    f.d.move.religion = f.a.move.religion;
    check(!w.AttackInto(f.a.actor, to) && f.gameplay.calls == 601 && f.stages.empty() &&
          f.a.move.attacks_remaining == 1, "no opposing religion, no draws or action");
    f.d.move.religion = 2;
    f.d.unit.health.damage = 90;
    f.d.unit.health.no_reduction_for_damage = true;
    f.d.unit.religion.SetRelicUponDeath(Relics::martyred_apostle);
    f.actions.victory_range = 0;
    Relics::Rules definitions{4, {0}, {{4}}, {{8, 4}}};
    definitions.buildings.resize(1);
    Relics::Culture culture{f.gameplay, definitions};
    GameCore::City::Buildings buildings{{{13}}};
    Relics::Buildings sites[]{{f.city.identity, buildings, {{0, {{8}}}}}};
    Relics::Player relics{f.grants.State(enemy).religion, f.grid, culture, sites};
    f.actions.relics = [&](Id owner) -> const Simulation::Relics::Player& {
        check(owner == enemy && !f.d.unit.operations.location.IsValid() && f.gameplay.calls == 603,
              "martyr dispatch after delayed death and both rolls");
        return relics;
    };
    w.effect = [&](Stage step, const GameCore::Combat::Results& r) {
        if (step == Stage::forget) check(f.gameplay.calls == 601, "proposal ends before damage draws");
        if (step == Stage::post_combat)
            check(r.type == Type::religious && f.city.faith.majority == 1, "pressure before later rewards");
        f.stages.push_back(step);
    };
    ops::Request request;
    check(GameCore::Unit::Operations::MoveTo::MakeRequest(f.registry, to, request), "religious order request");
    request.parameters->modifiers = 16;
    check(f.a.orders.Execute(request) == ops::Result::continued, "Move To executes religious combat");
    check(f.d.unit.operations.IsDelayedDeath() && f.a.unit.health.damage == 26 &&
          f.a.unit.operations.location == to && !f.a.move.attacks_remaining && !f.a.move.remaining_q8 &&
          f.a.unit.operations.queue.empty() && f.d.unit.operations.queue.empty(), "advance and attack exhaustion");
    check(f.stages == std::vector{Stage::propose, Stage::forget, Stage::defeated, Stage::death_notice,
          Stage::kill_points, Stage::post_combat, Stage::weariness, Stage::stats, Stage::game_signal,
          Stage::player_signal} && !f.a.xp.points && !f.d.xp.points && f.joint.empty(), "effects without XP");
    check(f.city.faith.entries[0].m_xPressure.raw == 50 * 256 && f.city.faith.entries[1].m_xPressure.raw == 250 * 256 &&
          culture.works.size() == 1 && sites[0].GetGreatWorkInSlot(0, 0) == 0 &&
          f.gameplay.calls == 604 && f.gameplay.seed == 0x85de4f29, "pressure after advance, two rolls and relic");
}

void generation() {
    Fixture f;
    auto r = f.result();
    auto& w = f.combat_world;
    GameCore::Combat::Results empty;
    check(!w.GenerateMeleeCombatResults(nullptr, nullptr) && !w.GenerateMeleeCombatResults(&empty, nullptr),
          "incomplete pair");
    w.GenerateMeleeUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.damage_to == 30 && r.defense.damage_to == 30 && r.retaliates && r.GetAttackerAdvances() &&
          r.attack.xp == 4 && r.defense.xp == 3 && f.gameplay.calls == 601, "average melee");
    check(RangedOperations::CalculateExperienceEarned(r, true, false) == 4 &&
          RangedOperations::CalculateExperienceEarned(r, false, true) == 4, "melee XP base and kill");
    f.d.unit.health.damage = 90;
    w.layers = {0, 3};
    f.grants.occupants.AddUnit({PlayerTypes(0), attacker, ComponentID::UNIT}, to, 3, f.grid);
    check(w.GenerateMeleeCombatResults(&r, &f.gameplay) && r.defense.final_damage_to >= 100 &&
          !r.GetAttackerAdvances() && r.attack.xp == 5 && r.defense.xp == 4 && f.gameplay.calls == 603,
          "second layer blocks advance and both XP roles use the defender kill flag");
    f.d.actor.retreat_when_killed = true;
    w.find_retreat = [](Actor&, bool probe) { return probe ? from : Initialization::invalid; };
    check(w.GenerateCombatResults(r, nullptr) && r.defense.GetFlag(0) && r.defense.damage_to == 9 &&
          r.defense.final_damage_to == 99 && r.attack.xp == 5, "kill XP before retreat");
    f.d.unit.health.formation_class = Combat::FormationClass::civilian;
    f.stages.clear();
    w.GenerateMeleeUnitVsUnitCombatResults(r, &f.gameplay);
    check(!r.attack.damage_to && !r.defense.damage_to && f.stages.empty() && f.gameplay.calls == 603,
          "no civilian proposal or draw");
}

void live_generation() {
    Fixture f;
    auto& w = f.combat_world;
    auto r = f.result();
    RangedOperations::PlotDefense defense{{-1, 3}, {3, -2}};
    auto& plot = f.tiles.plots.at(f.grid.GetPlotIndex(to));
    plot.feature = 0;
    check(!defense.GetDefenseModifier(plot), "absent terrain ignores feature");
    plot.terrain = 0;
    check(defense.GetDefenseModifier(plot) == 2, "signed terrain and feature defense");
    plot.feature = -1;
    check(defense.GetDefenseModifier(plot) == -1, "terrain without feature");
    plot.terrain = 1;
    plot.feature = 1;
    w.plot_defense = &defense;
    f.terrain.at(f.grid.GetPlotIndex(to)).river_crossings = 1 << f.grid.GetDirectionToPlot(to, from);
    auto& owner = f.grants.State(0);
    Fighter flanker{owner, 0, 2, {17, 12}, f.promotions, f};
    flanker.unit.levied = true;
    f.grants.occupants.AddUnit({PlayerTypes(0), 2, ComponentID::UNIT}, {17, 12}, 0, f.grid);
    f.a.unit.health.combat_adjacency = true;
    f.a.unit.health.per_adjacent_levy = 1;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, {.unit_grants = &f.grants}};
    auto& proposals = effects.GetCombatProposals();
    std::string events;
    proposals.proposed = [&](Hash id, auto& proposal) {
        check(proposal.plot == f.grid.GetPlot(to) && proposal.type == Combat::CombatType::melee &&
              proposals.GetCombatInfo(id) == &proposal, "live combat proposal");
        proposal.AdjustPlayerStrengthModifier(0, 4);
        proposal.AdjustPlayerStrengthModifier(enemy, 2);
        events += 'p';
    };
    proposals.destroyed = [&](Hash, auto&) { events += 'd'; };
    w.modifiers = [](const auto&) {
        Combat::MeleeContext context;
        context.other_attack_q8 = 128;
        return context;
    };
    r.SetDefenderRetaliates(false);
    r.attack.damage_from = 9;
    const auto occupants = f.placement.occupants;
    bool counted = false;
    f.placement.occupants = [&](PlotCoord p, Id layer) {
        check(r.attack.damage_to > 0 && r.defense.damage_from == r.attack.damage_to && events == "pd" &&
              r.attack.xp == 4 && r.defense.xp == 3 && !r.retaliates && !r.advances,
              "proposal, damage and XP before defender count");
        counted = true;
        return occupants(p, layer);
    };
    w.GenerateMeleeUnitVsUnitCombatResults(r, nullptr);
    f.placement.occupants = occupants;
    check(counted && r.retaliates && r.advances, "advance and retaliation after defender count");
    check(r.attack.strength.modifier_q8 == 8 * 256 && r.defense.strength.modifier_q8 == 8 * 256 &&
          r.defense.damage_from == r.attack.damage_to && r.attack.damage_from == 9 &&
          events == "pd" && !proposals.GetCombatInfo(1), "live flank, levy, plot, river and proposal bonuses");
    f.d.move.embarked = true;
    check(w.GenerateCombatResults(r, nullptr, false) && !r.defense.strength.modifier_q8 &&
          !r.defense.damage_from && r.retaliates, "embarked preview suppresses bonuses and retaliation roll");
    f.a.move.ignore_rivers = true;
    check(w.GenerateCombatResults(r, nullptr, true) && r.defense.strength.modifier_q8 == 3 * 256 &&
          !r.attack.damage_to && events == "pdpdpd", "execution keeps defense effects and ignores river");
    f.d.unit.health.formation_class = Combat::FormationClass::civilian;
    f.d.unit.health.max_damage = 65537;
    f.d.unit.health.combat = 32768;
    f.d.move.embarked = false;
    w.GenerateMeleeUnitVsUnitCombatResults(r, &f.gameplay);
    check(r.defense.maximum == 1 && r.defense.strength.base_q8 == -32768 * 256 && events == "pdpdpd" &&
          !r.defense.damage_to && f.gameplay.calls == 601, "signed short member storage and civilian bypass");

    CityTransfer::World territory{f.cities};
    w.territory = &territory;
    f.a.move.embarked = true;
    f.a.unit.health.era = Combat::Era{0, 11};
    auto& water = f.cities.plots.at(f.grid.GetPlotIndex(from));
    water.water = true;
    water.landmass = 3;
    f.cities.landmass_sizes[3] = 9;
    w.GenerateMeleeUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.base_q8 == 11 * 256, "small lake does not override embarkation");
    f.cities.landmass_sizes[3] = 10;
    w.GenerateMeleeUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.base_q8 == 20 * 256, "coastal landing applies before civilian branch");
}

void resolution() {
    for (const bool lethal : {false, true}) {
        Fixture f;
        auto& a = f.a;
        auto& w = f.combat_world;
        auto r = f.result();
        constexpr Hash escort = 8;
        a.player.units[escort] = a.move;
        a.group.formation.members.push_back(escort);
        a.group.find = [&](Hash id) -> GameCore::Unit::Operations::Manager* { return id == attacker ? &a.orders : nullptr; };
        r.advances = true;
        r.defense.damage_to = lethal ? 100 : 5;
        r.attack.damage_to = 6;
        a.move.can_heal_after_action = true;
        if (lethal) w.ResolveMeleeCombat(r);
        else w.ResolveMeleeUnitVsUnitCombat(r);
        check(a.move.remaining_q8 == 256 && a.player.units.at(escort).remaining_q8 == (lethal ? 256 : 512),
              "blocked movement charges unit, advance charges formation");
        check(a.orders.operations.location == (lethal ? to : from) && a.move.attacks_remaining == 1 &&
              a.move.eligible_to_heal && a.unit.health.eligible_to_heal && !a.orders.operations.needs_movement_completion,
              "placement and heal eligibility before attack decrement");
    }
    Fixture blocked;
    auto combat = blocked.result();
    combat.advances = true;
    blocked.moves.slowed_by_zoc = [](auto, auto, auto) { return true; };
    blocked.combat_world.ResolveMeleeUnitVsUnitCombat(combat);
    check(!blocked.a.move.remaining_q8 && blocked.a.orders.operations.location == from,
          "combat edge uses ZOC minimum even without advance");
    Fixture f;
    auto& w = f.combat_world;
    f.a.unit.health.damage = 97;
    f.a.actor.retreat_when_killed = true;
    f.d.actor.post_combat_heal = 2;
    f.a.orders.operations.fortify_turns = 1;
    f.d.orders.operations.automation = 2;
    f.a.orders.operations.needs_movement_completion = true;
    w.find_retreat = [](Actor&, bool) { return Initialization::invalid; };
    bool teleported = false;
    check(w.AttackInto(f.a.actor, to.x, to.y, &teleported) && teleported &&
          f.a.unit.health.IsDead() && f.kills == std::vector<Id>{enemy} &&
          f.hits == std::vector<Id>{enemy, 0, enemy}, "failed attacker retreat still sets flag, defender heals");
    check(!f.a.orders.operations.fortify_turns && !f.a.orders.operations.needs_movement_completion &&
          f.d.orders.operations.automation == -1 && !f.a.move.attacks_remaining &&
          f.stages[2] == Stage::attacker_defeated && f.stages[3] == Stage::attacker_death_notice,
          "preparation and attacker death effects");
}

void capture() {
    Fixture f;
    auto& w = f.combat_world;
    f.d.unit.health.damage = 90;
    f.a.move.move_after_attacking = 1;
    w.capture_allowed = [](const GameCore::Combat::Results&) { return true; };
    w.try_capture = [&](const GameCore::Combat::Results& r) {
        check(f.d.orders.operations.IsDelayedDeath() && r.location == to &&
              f.stages.back() == Stage::propose_melee, "capture inside proposal after kill");
        return 1;
    };
    bool flag = true;
    check(w.AttackInto(f.a.actor, f.grid.GetPlot(to), &flag) && flag && f.a.move.remaining_q8 == 256 &&
          f.a.orders.operations.location == to &&
          std::ranges::find(f.stages, Stage::death_notice) == f.stages.end(), "capture suppresses notice");
    Fixture civilian;
    civilian.d.move.formation_class = 2;
    civilian.d.unit.health.formation_class = Combat::FormationClass::civilian;
    civilian.d.unit.health.combat = civilian.d.move.combat = 0;
    civilian.moves.captures.try_capture = [](auto&, auto&, auto) { return 1; };
    check(civilian.combat_world.AttackInto(civilian.a.actor, to) && civilian.gameplay.calls == 601 &&
          civilian.hits.empty() && civilian.a.move.attacks_remaining == 1 &&
          civilian.a.unit.operations.location == from, "occupied civilian capture skips exchange and movement");
    civilian.moves.captures.try_capture = [](auto&, auto&, auto) { return 0; };
    check(civilian.combat_world.AttackInto(civilian.a.actor, to) &&
          civilian.d.unit.health.IsDead() && civilian.a.unit.operations.location == to &&
          civilian.a.move.remaining_q8 == 256 && civilian.a.move.attacks_remaining == 1 &&
          civilian.gameplay.calls == 601, "uncaptured civilian killed before ordinary movement");
}

void stacked_captures() {
    Fixture f;
    Fighter escort{f.grants.State(enemy), enemy, 99, to, f.promotions, f};
    escort.move.combat = 0;
    escort.move.religious_strength = 20;
    escort.move.religion = 42;
    f.grants.occupants.AddUnit({PlayerTypes(enemy), 99, ComponentID::UNIT}, to, 0, f.grid);
    f.combat_world.actor = [&](const Unit& u) -> Actor& {
        if (&u == &escort.move) return escort.actor;
        return &u == &f.a.move ? f.a.actor : f.d.actor;
    };
    std::string log;
    auto& effects = f.moves.captures;
    effects.try_capture = [&](auto& victim, auto& victor, auto p) {
        check(&victim == &escort.orders && &victor == &f.a.orders && p == to &&
              f.a.move.remaining_q8 == 256 && f.a.unit.operations.location == from, "cost before capture");
        log += 'c';
        return 0;
    };
    effects.kill = [&](auto& victim, bool delay, Id owner) {
        check(&victim == &escort.orders && delay && owner == 0, "escort death");
        log += 'k';
        f.lifetime.Kill(&escort.unit, delay, owner);
    };
    effects.notify = [&](auto&, auto&, Hash, PlotCoord p) {
        check(p == to, "escort notification");
        log += 'n';
    };
    effects.impact = [&](Id winner, Id religion, PlotCoord p, Id owner, bool kill) {
        check(winner == -1 && religion == 42 && p == to && owner == 0 && kill, "religion on loss");
        log += 'r';
    };
    f.d.unit.health.damage = 95;
    check(f.combat_world.AttackInto(f.a.actor, to) && log == "cknr" && f.a.orders.operations.location == to,
          "advancing formation handles civilian occupant before placement");
}

void victory_points() {
    Fixture f;
    auto& w = f.combat_world;
    GameCore::Game::GreatPeople people;
    people.classes.resize(3);
    people.present = {{0, -1, 2, 0}, {1, -1, 3, 0}, {2, -1, 4, 0}};
    GreatPeople::Player p{0, true, true}, other{enemy, true, true};
    p.has_spawn_location = [](Id type) { return type != 2; };
    other.has_spawn_location = [](Id) { return false; };
    GameCore::Player::GreatPeoplePoints points{people, &p}, defending{people, &other};
    w.people = &people;
    w.victory[0].points = &points;
    w.victory[enemy].points = &defending;
    auto r = f.result();
    auto& a = f.a.actor;
    a.points_per_kill = {3, 4, 5};
    a.points_per_strength = {23, 19, 22};
    check(a.GetBonusPointsPerKill(1) == 4 && !a.GetBonusPointsPerKill(-1) && !a.GetBonusPointsPerKill(3) &&
          a.GetBonusPointsPerKillStrength(2) == 22 && !a.GetBonusPointsPerKillStrength(-1) &&
          !a.GetBonusPointsPerKillStrength(3), "signed class lookup and missing rows");
    f.d.unit.health.damage = 100;
    points.SetGreatPersonClassNoPoints(1, true);
    f.grants.economic = Economic{150};
    f.config.slots[enemy].level = Initialization::major;
    std::vector<Id> events;
    people.points_changed = [&](Id owner, Id type, Id, Id delta) {
        check(owner == 0 && f.a.unit.health.damage == 7, "points before healing");
        events.push_back(type * 100 + (delta >> 8));
    };
    f.a.unit.health.damage = 7;
    a.post_combat_heal = 4;
    w.AwardPostCombatEffects(r);
    check(events == std::vector<Id>{3, 6, 104} && points.GetPointsTotal(0) == 9 * 256 &&
          points.GetPointsTotal(1) == 4 * 256 && !points.GetPointsTotal(2) && f.a.unit.health.damage == 3,
          "flat then speed-adjusted strength, class block on flat only and spawn exclusion");
    people.points_changed = {};
    f.config.slots[enemy].level = Initialization::barbarian;
    w.AwardPostCombatEffects(r);
    check(points.GetPointsTotal(0) == 12 * 256 && points.GetPointsTotal(1) == 4 * 256,
          "no strength award for a barbarian");
    f.a.unit.health.damage = 100;
    f.d.unit.health.damage = 0;
    f.d.actor.points_per_kill = {-3, 4, 5};
    f.d.actor.points_per_strength = {25};
    defending.SetPointsTotal(0, 9 * 256);
    defending.SetGreatPersonClassNoPoints(2, true);
    w.AwardPostCombatEffects(r);
    check(defending.GetPointsTotal(0) == 6 * 256 && defending.GetPointsTotal(1) == 4 * 256 &&
          !defending.GetPointsTotal(2), "defending flat grants can subtract and bypass spawn lookup");
    r.type = Type::icbm;
    w.AwardPostCombatEffects(r);
    check(defending.GetPointsTotal(0) == 6 * 256, "unsupported type omits victory awards");
}

void victory_loyalty() {
    Siege f;
    auto& w = f.combat_world;
    f.game.players[0].id = 0;
    auto& city = f.create();
    check(&f.transfers.pressure.player(0).GetPlayer() == &f.game.players[0] &&
          city.identity.trade_city == &city.GetTrade(), "transfer views bind player and city trade");
    CityTransfer::Player attacker{f.transfers, 0}, defender{f.transfers, 1};
    CityTransfer::Roster first{attacker}, second{defender};
    for (int id : {0, 1}) {
        f.game.player_to_index[id] = f.game.player_to_id[id] = f.game.players[id].id = id;
        f.game.processor.players[id].valid = true;
    }
    Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
    GameEffects::Instance effects{objects.pool};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), {}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty> factory;
    definition->arguments = {{"Amount", "5"}, {"AdditionalGoldenAge", "2"}};
    auto local = factory.Create(params);
    definition->arguments = {{"Amount", "-3"}, {"AffectLocal", "false"}};
    auto foreign = factory.Create(params);
    auto subject = objects.MakeObject(f.game.GetPlayer(0));
    check(local && foreign && local->Apply(subject, 0) && foreign->Apply(subject, 1), "live victory modifiers");
    auto& bonuses = f.transfers.loyalty.at(0);
    check(bonuses.GetPostCombatLocalLoyalty() == 5 && bonuses.GetPostCombatForeignLoyalty() == -3 &&
          bonuses.GetAdditionalGoldenAgePostCombatLoyalty() == 2, "independent loyalty fields");
    Score::Eras scores;
    GameCore::Game::GreatPeople people;
    GameCore::Game::Eras ages{f.game, people, f.techs, f.culture, scores};
    ages.golden.resize(64);
    f.transfers.eras = &ages;
    city.identity.loyalty_q8 = 50 * 256;
    f.d.unit.health.damage = 100;
    f.d.move.owner = 1;
    auto r = f.Fixture::result();
    r.type = Type::ranged;
    r.location = {1, 1};
    ages.golden[0] = true;
    w.AwardPostCombatEffects(r);
    check(city.identity.loyalty_q8 == 47 * 256, "winner plot owner and defeated player's age");
    ages.golden[1] = true;
    w.AwardPostCombatEffects(r);
    check(city.identity.loyalty_q8 == 46 * 256, "golden loser offsets foreign loss");
    f.d.move.owner = enemy;
    ages.golden[enemy] = true;
    w.AwardPostCombatEffects(r);
    check(city.identity.loyalty_q8 == 46 * 256, "neutral territory gives no golden bonus");
    f.a.unit.health.damage = 100;
    f.d.unit.health.damage = 0;
    f.d.move.owner = 1;
    check(local->Apply(objects.MakeObject(f.game.GetPlayer(1)), 2), "defender receives the same local modifier");
    w.AwardPostCombatEffects(r);
    check(city.identity.loyalty_q8 == 53 * 256, "defender victory recovers local loyalty");
}

void victory_yields() {
    Fixture f;
    auto& w = f.combat_world;
    auto& grants = f.grants;
    auto& a = f.a.actor;
    auto& d = f.d.actor;
    check(a.GetEra(grants) == -1, "missing unit definition");
    grants.types.resize(2);
    f.d.unit.type = 1;
    f.techs.eras = {{7}, {3}, {7}, {9}};
    f.techs.definitions = {{200, 0}};
    f.culture.definitions = {{200, 2}, {200, 3}};
    Simulation::Test::SetResearchNodes(f.techs, {{0, true, 200 * 256}});
    Simulation::Test::SetResearchNodes(f.culture, {{0, true, 200 * 256}, {1, true, 200 * 256}});
    auto& player = grants.State(0);
    player.techs.Reset(f.techs);
    player.culture = GameCore::Player::Culture{f.culture};
    player.techs.queue = player.culture.queue = {0};
    grants.types[0].tech = grants.types[0].civic = 0;
    check(a.GetEra(grants) == 0 && d.GetEra(grants) == 1, "tech wins chronology tie and earliest fallback");
    grants.types[0].civic = 1;
    grants.types[1].class_all_eras = true;
    f.game.players[enemy].era = 2;
    check(a.GetEra(grants) == 3 && d.GetEra(grants) == 2, "later civic and current player era");
    f.game.players[enemy].era = -1;
    check(d.GetEra(grants) == 1, "unknown player era falls through");
    GameEffects::CombatProposals proposals;
    w.proposals = &proposals;
    auto r = f.result();
    f.d.unit.health.damage = 100;
    f.d.move.religious_strength = 33;
    const auto& yields = f.defs.types;
    grants.economic = Economic{150};
    Hash last_id = 0;
    proposals.proposed = [&](Hash id, auto& proposal) {
        last_id = id;
        check(proposal.plot == f.grid.GetPlot(to) && proposal.type == Combat::CombatType::melee,
              "fresh post-combat proposal at battle location");
        proposal.AddPostCombatYield(enemy, yields.gold, 100, false, false);
        proposal.AddPostCombatYield(0, yields.science, 23, true, false);
        proposal.AddPostCombatYield(0, yields.culture, 20, false, false);
        proposal.AddPostCombatYield(0, yields.faith, 50, true, true);
        proposal.AddPostCombatYield(0, yields.gold, 25, false, false);
        proposal.AddPostCombatYield(0, yields.gold, -10, false, false);
        proposal.AddPostCombatYield(0, yields.production, 500, false, false);
    };
    w.AwardPostCombatEffects(r);
    check(last_id && !proposals.GetCombatInfo(last_id) && player.techs.progress_q8.at(0) == 6 * 256 &&
          player.culture.progress_q8.at(0) == 6 * 256 && f.faith.players[0].GetFaithBalance() == 24 * 256 &&
          player.treasury.GetGoldBalance() == 12 * 256, "ordered awards use truncated shared strength then speed");
    f.game.players[enemy].era = 3;
    w.AwardPostCombatEffects(r);
    check(player.techs.progress_q8.at(0) == 6 * 256 && f.faith.players[0].GetFaithBalance() == 24 * 256 &&
          player.treasury.GetGoldBalance() == 24 * 256, "era rejection still changes running strength");
    f.d.move.religious_strength = 0;
    w.AwardPostCombatEffects(r);
    check(player.treasury.GetGoldBalance() == 39 * 256, "nonpositive religious strength becomes minus 100");
    f.a.unit.health.damage = 100;
    f.d.unit.health.damage = 0;
    w.AwardPostCombatEffects(r);
    check(grants.State(enemy).treasury.GetGoldBalance() == 30 * 256 && !proposals.GetCombatInfo(last_id),
          "defending winner selects own rewards");
}

void retreat_search() {
    Fixture f;
    auto& w = f.combat_world;
    Hash log = 0;
    w.Initialize([&](Hash key) { log = key; });
    check(log == 0x13f5d8ac, "combat log registration");
    auto& placement = f.placement;
    check(w.IsEnemyOrZOC(0, to, placement), "enemy on plot bypasses zone query");
    placement.dead = [](const auto&) { return false; };
    placement.zoc = [](const auto&) { return true; };
    auto& terrain = f.terrain.at(f.grid.GetPlotIndex(from));
    check(w.IsEnemyOrZOC(0, from, placement), "adjacent land zone");
    terrain.water = true;
    check(!w.IsEnemyOrZOC(0, from, placement), "land zone misses water");
    f.d.move.domain = 0;
    check(w.IsEnemyOrZOC(0, from, placement), "water zone");
    f.d.move.domain = 2;
    check(!w.FindRetreatWhenKilledPlot(nullptr, false).IsValid() &&
          !w.FindRetreatWhenKilledPlot(&f.d.actor, true).IsValid(), "missing unit or definition");
    f.grants.types.push_back({.hash = 100});
    auto& sites = w.retreats[enemy];
    const PlotCoord far{12, 12}, close{19, 12}, equal{17, 12}, blocked{18, 13};
    const auto index = [&](PlotCoord p) { return f.grid.GetPlotIndex(p); };
    auto& city = f.cities.players[enemy].cities.try_emplace(22, WorkerCityID{enemy, 22},
        f.grants.State(enemy).religion).first->second;
    city.buildings.entries.resize(2);
    city.buildings.SetBuildingLocation(0, index(to));
    city.buildings.SetBuildingLocation(1, index(far));
    sites.cities = &f.cities.players[enemy];
    w.retreat_rules = {{101, 1, 6}, {100, 0, -1}, {100, 1, 7}};
    sites.improvement_plots = {-1, index(to), index(blocked), index(close), index(equal)};
    for (auto p : {to, blocked, close, equal}) f.tiles.plots.at(index(p)).improvement = 7;
    f.terrain.at(index(blocked)).impassable = true;
    check(w.FindRetreatWhenKilledPlot(&f.d.actor, true) == far &&
          w.FindRetreatWhenKilledPlot(&f.d.actor, false) == close,
          "probe takes first valid building, placement chooses nearest and keeps first tie");
    f.tiles.plots.at(index(close)).pillaged = true;
    check(w.FindRetreatWhenKilledPlot(&f.d.actor, false) == equal, "pillaged improvements skipped");
    f.tiles.plots.at(index(equal)).improvement = 6;
    f.terrain.at(index(far)).impassable = true;
    check(!w.FindRetreatWhenKilledPlot(&f.d.actor, false).IsValid(), "no valid site");
    f.tiles.plots.at(index(close)).pillaged = false;
    auto r = f.result();
    f.d.unit.health.damage = 95;
    check(w.GenerateCombatResults(r, nullptr) && r.defense.GetFlag(0) &&
          r.GetFinalDamageTo(Slot::defender) == 99, "matching retreat definition protects last point");
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
    w.AwardPostCombatEffects(r);
    check(f.d.orders.operations.location == close && f.gameplay.calls == 601,
          "post-combat placement reruns search without a draw");
}

void forced_retreat() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a;
    auto& d = f.d;
    auto r = f.result();
    auto retreat = [&] { return w.TryForcedRetreat(&a.actor, &d.actor, r, 1); };
    check(!retreat() && !w.TryForcedRetreat(nullptr, &d.actor, r, 1), "tie or missing attacker");
    r.SetDamageTo(Slot::attacker, 15);
    r.SetDamageTo(Slot::defender, 20);
    d.move.combat = 0;
    check(!retreat(), "noncombat defender");
    d.move.combat = 20;
    d.orders.formation = nullptr;
    check(!retreat(), "no formation");
    d.orders.formation = &d.group;
    using Direction = Hexspace::Direction;
    const auto dir = Direction::TurnAround(f.grid.GetDirectionToPlot(to, from));
    const auto beyond = f.grid.GetAdjacentPlotLocation(to, dir);
    const auto right = f.grid.GetAdjacentPlotLocation(to, Direction::TurnRight(dir));
    const auto left = f.grid.GetAdjacentPlotLocation(to, Direction::TurnLeft(dir));
    ops::MoveServices defense{d.player, f};
    d.orders.moves = &defense;
    std::vector<PlotCoord> tried;
    auto chosen = Initialization::invalid;
    defense.validate = [&](const auto&, PlotCoord p, auto, auto*, auto, auto) {
        tried.push_back(p);
        return int(p == chosen);
    };
    r.SetCombatStrength(Slot::attacker, 18);
    r.SetStrengthModifier(Slot::attacker, 2);
    r.SetCombatStrength(Slot::defender, 21);
    r.SetStrengthModifier(Slot::defender, -1);
    d.unit.health.damage = 20;
    check(!retreat() && tried == std::vector<PlotCoord>{beyond, right, left} &&
          d.unit.health.damage == 44 && f.gameplay.calls == 601 && r.GetDamageTo(Slot::defender) == 20,
          "blocked retreat applies average damage difference without mutating results or RNG");
    tried.clear();
    r.SetDamageTo(Slot::defender, 55);
    check(!retreat() && d.unit.health.damage == 33, "negative pushback difference is applied");
    tried.clear();
    d.orders.operations.location = center;
    a.orders.operations.location = approach;
    check(!retreat() && tried.empty() && d.unit.health.damage == 33, "map edge bypasses side plots and damage");
    d.orders.operations.location = to;
    a.orders.operations.location = from;

    defense.finder = &f.finder;
    chosen = left;
    std::string order;
    defense.placement = [&](GameCore::Unit::Operations::Manager& m, PlotCoord p, Hash flags, Hash validate) {
        check(&m == &d.orders && p == chosen && flags == 1 && !validate, "defender placement");
        order += 'D';
        m.operations.SetNeedsMovementCompletion(true);
        m.operations.location = m.formation->location = p;
        return 1;
    };
    f.moves.placement = [&](GameCore::Unit::Operations::Manager& m, PlotCoord p, Hash flags, Hash validate) {
        check(&m == &a.orders && p == to && flags == 1 && !validate &&
              !d.orders.operations.GetNeedsMovementCompletion(), "defender completes before attacker");
        order += 'A';
        m.operations.SetNeedsMovementCompletion(true);
        m.operations.location = m.formation->location = p;
        return 1;
    };
    Fighter victim{f.grants.State(enemy), enemy, 99, to, f.promotions, f};
    victim.move.combat = 0;
    victim.move.religious_strength = 25;
    victim.move.religion = 4;
    Fighter spy{f.grants.State(enemy), enemy, 98, to, f.promotions, f};
    spy.move.combat = 0;
    spy.unit.type = 1;
    f.grants.types.resize(2);
    f.grants.types[1].spy = true;
    f.grants.occupants.AddUnit({PlayerTypes(enemy), 98, ComponentID::UNIT}, to, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(enemy), 99, ComponentID::UNIT}, to, 0, f.grid);
    w.actor = [&](const Unit& u) -> Actor& {
        if (&u == &victim.move) return victim.actor;
        if (&u == &spy.move) return spy.actor;
        return &u == &d.move ? d.actor : a.actor;
    };
    a.group.formation.can_capture = true;
    auto& effects = f.moves.captures;
    effects.try_capture = [&](auto& unit, auto& captor, PlotCoord p) {
        check(&unit == &victim.orders && &captor == &a.orders && p == to &&
              captor.operations.GetNeedsMovementCompletion(), "capture before attacker completion");
        order += 'C';
        return 0;
    };
    effects.kill = [&](auto&, bool delay, Id who) { check(delay && !who, "capture failure"); order += 'K'; };
    effects.notify = [&](auto&, auto&, Hash kind, PlotCoord p) {
        check(kind == 0x3f11d594 && p == to, "death notice");
        order += 'N';
    };
    effects.impact = [&](Id winner, Id religion, PlotCoord p, Id owner, bool killed) {
        check(winner == -1 && religion == 4 && p == to && !owner && killed, "religious impact");
        order += 'R';
    };
    check(retreat() && order == "DACKNR" && tried == std::vector<PlotCoord>{beyond, right, left} &&
          d.orders.operations.location == left && !a.orders.operations.GetNeedsMovementCompletion() &&
          f.gameplay.calls == 601, "left fallback, spy excluded, capture failure ordering");

    Fixture blocked;
    auto hit = blocked.result();
    hit.type = Type::ranged;
    hit.SetDamageTo(Slot::defender, 20);
    hit.SetCombatStrength(Slot::attacker, 20);
    hit.SetCombatStrength(Slot::defender, 20);
    ops::MoveServices services{blocked.d.player, blocked};
    blocked.d.orders.moves = &services;
    services.validate = [](const auto&, PlotCoord, auto, auto*, auto, auto) { return 0; };
    blocked.a.actor.force_retreat = true;
    blocked.combat_world.ResolveCombat(hit);
    check(blocked.d.unit.health.damage == 44 && blocked.hits == std::vector<Id>{enemy, enemy} &&
          blocked.gameplay.calls == 601 && std::ranges::find(blocked.stages, Stage::force_retreat) == blocked.stages.end(),
          "resolution applies the second hit through live movement and health services");
}

void retreat_placement() {
    Fixture f;
    auto& w = f.combat_world;
    Fighter interceptor{f.grants.State(0), 0, 10, from, f.promotions, f};
    Fighter support{f.grants.State(0), 0, 11, from, f.promotions, f};
    auto r = f.result();
    r.type = Type::icbm;
    r.SetUnit(Slot::interceptor, &interceptor.actor);
    r.SetUnit(Slot::anti_air, &support.actor);
    for (auto* m : {&r.attack, &r.defense, &r.interceptor.hit, &r.anti_air.hit}) m->SetFlag(0, true);
    const PlotCoord destination{20, 10};
    std::vector<Hash> order;
    w.find_retreat = [&](Actor& a, bool test) {
        check(!test, "real retreat lookup");
        order.push_back(a.orders.context.unit_id);
        return &a == &f.d.actor ? destination : Initialization::invalid;
    };
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
    w.AwardPostCombatEffects(r);
    check(order == std::vector<Hash>{attacker, defender, 10, 11} && f.d.unit.operations.location == destination &&
          f.grants.occupants.GetUnits(to).empty() && f.grants.occupants.GetUnits(destination).size() == 1 &&
          !f.d.unit.operations.needs_movement_completion && f.a.unit.operations.location == from,
          "retreat visits all four slots, invalid destinations stay put");
}

void aftermath() {
    Fixture f;
    auto r = f.result();
    auto& w = f.combat_world;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = objects.MakeObject(&f.a.unit);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(def), {}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal> factory;
    auto zero = factory.Create(params);
    check(zero && zero->Apply(subject, 1) && !f.a.actor.GetPostCombatHeal(), "default post-combat amount");
    def->arguments = {{"Amount", "10.00390625"}};
    auto bonus = factory.Create(params);
    f.a.unit.EditCombatModifiers().ChangePostCombatHeal(1);
    check(bonus && bonus->Apply(subject, 2) && f.a.actor.GetPostCombatHeal() == 11, "post-combat bonus stacks");
    f.a.unit.health.damage = 9;
    w.AwardPostCombatEffects(r);
    check(f.a.unit.health.damage == 9 && f.a.actor.GetPostCombatHeal() == 11, "heal only after a kill");
    f.d.unit.health.damage = 100;
    w.AwardPostCombatEffects(r);
    check(!f.a.unit.health.damage && f.hits == std::vector<Id>{0}, "winner heals through instance damage");
    check(bonus->Remove(subject, 2) && f.a.actor.GetPostCombatHeal() == 1, "remove only the effect's amount");
    GameCore::Player::Diplomacy a, d;
    War war{[&](Id owner, Id) {
        using CityRangeAttack::Weariness;
        return owner == 0 ? Weariness{a, 51, 20, 5} : Weariness{d, 4, 25, -10, -20};
    }, 15};
    war.ApplyWarWeariness(r, f.placement);
    check(!a.weariness[enemy] && !d.weariness[0], "no weariness for non-major pair");
    f.a.unit.health.major = f.d.unit.health.major = true;
    f.terrain[f.grid.GetPlotIndex(to)].owner = enemy;
    war.ApplyWarWeariness(r, f.placement);
    check(a.weariness[enemy] == 50 && d.weariness[0] == 52, "foreign attack and domestic loss");
    f.terrain[f.grid.GetPlotIndex(to)].owner = -1;
    f.a.unit.health.damage = 100;
    f.d.unit.health.damage = 0;
    war.ApplyWarWeariness(r, f.placement);
    check(a.weariness[enemy] == 176 && d.weariness[0] == 83, "foreign attacker loss");
    f.a.unit.health.damage = 0;
    w.war = &war;
    w.ResolveCombat(r);
    check(a.weariness[enemy] == 226 && d.weariness[0] == 114 &&
          std::ranges::find(f.stages, Stage::weariness) == f.stages.end(),
          "bound diplomacy updates replace external weariness");
}

} // namespace

int main() {
    try {
        legality();
        selection();
        religious_bonuses();
        religious_generation();
        religious_resolution();
        religious_pressure();
        religious_order();
        generation();
        live_generation();
        resolution();
        capture();
        stacked_captures();
        aftermath();
        victory_points();
        victory_loyalty();
        victory_yields();
        retreat_search();
        forced_retreat();
        retreat_placement();
        archive();
        wall_modifiers();
        adjacent_walls();
        wall_damage();
        district_generation();
        siege_archive();
        district_resolution();
        garrisons();
        conquest_buildings();
        conquest_decisions();
        conquest_upgrades();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
