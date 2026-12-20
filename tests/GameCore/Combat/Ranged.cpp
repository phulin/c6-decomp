#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Cache/Entry.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/UnitCombat.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Effects/CityCombat.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "AssaultRules.hpp"
#include "CampAttackRules.hpp"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "BehaviorTreeGame.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "TacticalRules.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace GameCore::AI {
struct TacticalAttackTest {
    static auto find(Tactical& ai, const Map::Plot::Instance* plot, bool ranged, bool ignoreDistrict) {
        IdList ids;
        if (ai.FindUnitsInStrikingDistance(plot, 2, ranged, ignoreDistrict, UnitAITypes{-1}))
            for (const auto& unit : ai.m_UnitsForMove) {
                if (unit.GetTarget() != plot) throw std::runtime_error("wrong tactical target plot");
                ids.push_back(unit.GetID());
            }
        return ids;
    }
    static bool rampage(Tactical& ai) {
        ai.m_UnitsForMove.clear();
        ai.PlotBarbarianRampageMoves();
        return !ai.m_UnitsForMove.empty();
    }
    static void single(Tactical& ai, const AiTarget& enemy, const Map::Plot::Instance* plot,
                       int self, int damage, bool equal, bool survive) {
        TacticalUnit candidate;
        candidate.SetID(int(*ai.m_CurrentTurnUnits.begin()));
        candidate.SetExpectedSelfDamage(self);
        candidate.SetExpectedTargetDamage(damage);
        ai.m_UnitsForMove.clear();
        ai.m_UnitsForMove.push_back(candidate);
        ai.ExecuteAttack(enemy, plot, equal, survive);
    }
    static void attack(Tactical& ai, AiTargetType type, bool poorOdds) {
        ai.PlotAttackUnitMoves(type, poorOdds);
    }
};

struct TacticalCampTest {
    static void defend(Tactical& tactical, IDType id, PlotCoord camp) {
        TacticalUnit defender;
        defender.SetID(int(id));
        tactical.m_UnitsForMove.push_back(defender);
        tactical.ExecuteCampDefense(camp);
    }
};
} // namespace GameCore::AI

namespace {
using namespace Simulation;
using namespace Simulation::RangedOperations;
using Stage = RangedOperations::Step;
using Orders = UnitOperations::Definitions;
constexpr PlotCoord from{18, 12}, to{18, 13};
constexpr Hash archer = 196610, warrior = 65536;
constexpr Id barbarian = 63;
constexpr Hash outer = TurnDistrict::outer, garrison = TurnDistrict::garrison;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

Orders definitions() {
    std::vector<GameCore::Definition::UnitOperation> rows;
    for (Hash i = 0; i < 26; ++i) rows.push_back({0x10000000 + i});
    rows.push_back({0x09d0292a});
    rows.push_back({0x1f633b1e});
    rows.push_back({0x7fa205d1});
    rows.push_back({0x98eca9ea});
    return Orders{std::move(rows)};
}

struct Participant {
    Simulation::Movement::Player& player;
    GameCore::Unit::Instance& unit;
    Simulation::Movement::Unit& move;
    ops::Context context;
    GameCore::Pathfinder::ResultNodeArray path;
    ops::FormationState group;
    GameCore::Unit::Operations::Manager manager;
    TurnUnit turn;
    UnitMaintenance maintenance;
    bool promote = false, notice = false;
    GameCore::Unit::Experience xp;
    Actor actor;

    Participant(Initialization::GrantPlayer& owner, Id player_id, Hash id, PlotCoord location,
                PlayerPromotions& promotions, ops::Effects& effects)
        : player(owner.movement), unit(owner.units.emplace(id,
              GameCore::Unit::Instance{player_id, 0, id}).first->second),
          move(player.units[id]),
          context{player_id, id, 0, -1, 1, -1, -1, true, true, true, false, false, true, true, 1, 1},
          group{player.formations[id], location, {}},
          manager{move, unit.operations, &path, context, effects, &group},
          turn{move, unit.health, unit.operations}, maintenance{turn},
          xp{unit, unit.health, promotions, promote, notice}, actor{manager, maintenance, {xp}} {
        group.find = [this](Hash) { return &manager; };
        group.formation.members = {id};
        group.formation.remaining_q8 = move.remaining_q8 = 512;
        move.formation = id;
        move.domain = 2;
        move.base_moves = 2;
        move.type = 0;
        move.formation_class = 0;
        move.owner = player_id;
        move.activity = ops::awake;
        move.combat = unit.health.combat = id == archer ? 15 : 20;
        move.ranged_combat = id == archer ? 25 : 0;
        unit.health.barbarian = player_id == barbarian;
        unit.operations.location = location;
        unit.range = unit.sight = 2;
        context.visible_to_any_human = [](PlotCoord) { return true; };
    }
};

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects, CityEndEffects {
    using Id = RangedOperations::Id;
    Simulation::Map::LiveCityMap grid{44, 26, true, false};
    GameCore::Map::Improvement::Yields tiles{grid, defs};
    GameCore::Map::Improvement::Builder arenaBuilder{cities, tiles};
    Wonders::World arenaLand{arenaBuilder};
    GameCore::Map::Instance arena;
    GameCore::Map::Player::Visibility::Manager& vision = arena.EditPlayerVisibility();
    GameCore::Unit::Sight::Manager sight{grants, tiles, vision};
    PromotionUnitType promoted_types[1]{};
    PlayerPromotions promotions{gameplay, 5, promoted_types, {}};
    Participant a{grants.State(0), 0, archer, from, promotions, *this};
    Participant d{grants.State(barbarian), barbarian, warrior, to, promotions, *this};
    GameCore::Rules::Players::Shared::Instance placement{grid, a.group.formation, a.player.units, 0, 0};
    Simulation::Movement::Plot empty{}, target{};
    std::vector<const Simulation::Movement::Unit*> defenders{nullptr, &d.move};
    Id hp = 0, wall = 0;
    TurnDistrict damage{8, hp, wall};
    Site site{barbarian, 20 * 256, true};
    District district{site, damage, *this};
    GameCore::Combat::Manager combat_world{sight, gameplay, *this, *this,
        [&](const auto& unit) -> Actor& { return &unit == &a.move ? a.actor : d.actor; },
        [&](const auto&) -> const GameCore::Rules::Players::Shared::Instance& { return placement; },
        [&](const auto&) -> District& { return district; }};
    GameCore::Unit::Operations::RangeAttack handler{combat_world};
    Orders rows = definitions();
    Registry registry{rows};
    ops::Request request;
    std::vector<ops::Event> events;
    std::vector<Stage> stages;
    std::vector<Hash> damage_types;
    std::vector<std::pair<Id, Id>> awards;
    Id kills = 0;

    GameCore::Map::IInstance& bindGrid() {
        game.map = &grid;
        return grid;
    }

    Fixture() : arena(bindGrid(), arenaLand) {
        game.visibility = &vision;
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, barbarian};
        for (Id owner : game.allocation) {
            processor.players[owner].valid = processor.players[owner].alive = true;
            placement.players[owner] = {&grants.State(owner).movement, true, true, owner, true};
        }
        vision.Initialize(44, 26, true, false);
        vision.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, grid.GetPlotIndex(to), 1);
        a.unit.vision.plots.emplace_back(grid.GetPlotIndex(to), 1);
        placement.definitions[0] = {};
        placement.relations.player_count = 64;
        placement.relations.war_types.resize(64 * 63 / 2, 0);
        placement.plot = [&](PlotCoord p) -> const Simulation::Movement::Plot& { return p == to ? target : empty; };
        placement.location = [&](const Simulation::Movement::Unit& u) { return &u == &d.move ? to : from; };
        placement.delayed_death = [&](const Simulation::Movement::Unit& u) {
            return combat_world.actor(u).orders.operations.IsDelayedDeath();
        };
        placement.occupants = [&](PlotCoord p, Id layer) -> Simulation::Movement::Occupants {
            if (p == to && layer == d.move.layer) return defenders;
            return {};
        };
        placement.visible = [&](Id owner, PlotCoord p) { return vision.GetVisibility(owner).IsVisible(p); };
        placement.hidden_visible = [](Id, PlotCoord) { return false; };
        combat_world.can_declare = [](Id, Id) { return false; };
        combat_world.effect = [&](Stage step, const GameCore::Combat::Results&) { stages.push_back(step); };
        combat_world.joint_war_xp = [&](Id owner, Id, PlotCoord p, Id value) {
            check(p == to, "joint war location");
            awards.emplace_back(owner, value);
        };
        district.location = to;
        damage.garrison_max = 200;
        damage.outer_max = 100;
        a.context.map = d.context.map = &grid;
        registry.Initialize();
        registry.RegisterAvailable({.ranged = &combat_world});
        check(registry.GetHandlerFromHash(GameCore::Unit::Operations::RangeAttack::GetOperationHash()), "register attack");
        registry.Bind(a.context);
        registry.Bind(d.context);
        check(GameCore::Unit::Operations::RangeAttack::MakeRequest(registry, to, request), "make attack request");
        gameplay.seed = 0xb3d48262;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.SetSynchronous(true);
    }

    GameCore::Combat::Results units() { return {&a.actor, &d.actor, nullptr, to, Type::ranged}; }
    GameCore::Combat::Results buildings() { return {&a.actor, nullptr, &district, to, Type::ranged}; }
    void Kill(Combat::MeleeUnit& target, bool delay, Id killer) override {
        check(&target == &d.unit.health && delay && killer == 0, "delayed death attribution");
        ++kills;
        target.delayed_death = d.unit.operations.delayed_death = true;
    }
    void DamageChanged(const Combat::MeleeUnit& victim, Id now, Id old, Id maximum) override {
        check(&victim == &d.unit.health && now > old && maximum == victim.max_damage, "damage event");
    }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override { throw std::runtime_error("heal queue"); }
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override { throw std::runtime_error("heal"); }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event e) override { events.push_back(e); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void StartDestroy(Hash, Id) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(Id, Hash) override { return &damage; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(Id, Hash, Hash) override {}
    Id GarrisonHeal() const override { return 0; }
    bool IsMajor(Id owner) const override { return owner == 0; }
    bool CanRaze(Hash, Id) const override { return false; }
    void ReportDamage(Hash id, Hash defense, Id, Id) override {
        check(id == damage.id, "district identity");
        damage_types.push_back(defense);
    }
};

std::uint64_t fingerprint(std::string_view bytes) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : bytes) hash = (hash ^ c) * 1099511628211ull;
    return hash;
}

void registration() {
    Fixture f;
    auto& h = f.handler;
    auto& w = f.combat_world;
    check(GameCore::Unit::Operations::RangeAttack::GetOperationHash() == 0x09d0292a && h.hash == 0x09d0292a &&
          h.GetType() == -1 && GameCore::Unit::Operations::RangeAttack::Create(w)->hash == h.hash, "constructor and factory");
    check(GameCore::Unit::Operations::RangeAttack::GetOperationType(f.a.context) == 26 && f.registry.GetHandler(26)->hash == h.hash,
          "archived runtime index");
    auto p = h.MakeParameters();
    check(dynamic_cast<GameCore::SharedParameters::SingleLocation*>(p.get()) && !p->target.IsValid(),
          "SingleLocation allocation");
    Orders none{{}};
    Registry missing{none};
    auto request = f.request;
    check(!GameCore::Unit::Operations::RangeAttack::Register(missing, w) && !GameCore::Unit::Operations::RangeAttack::MakeRequest(missing, from, request) &&
          request.parameters == f.request.parameters, "missing definition leaves output alone");
    request.flags = 7;
    check(GameCore::Unit::Operations::RangeAttack::MakeRequest(f.registry, from, request) && request.parameters->target == from &&
          request.parameters != f.request.parameters && request.flags == 7, "replace parameters only");
    UnitOperations::Arguments args{{UnitOperations::Key::x, 18}, {UnitOperations::Key::y, 13}};
    check(f.registry.MakeRequest(h.hash, args, request) && request.parameters->target == to,
          "typed location request");
    std::ostringstream body;
    UnitOperations::Codec{f.registry}.PutInBufferBody(body, {0, archer, f.request, ops::InsertMode::use_request});
    check(body.str().size() == 40 && fingerprint(body.str()) == 0x8ffc82193f34d7a5ull,
          "archived command body");
}

void actor_fields() {
    Fixture f;
    auto& a = f.a.actor;
    check(a.GetRange() == 2 && a.GetFormationUnitCount() == 1 && !a.GetCanAttackAfterMoving(),
          "range, formation and attack defaults");
    f.a.manager.formation = nullptr;
    check(a.GetFormationUnitCount() == -1, "no formation");
    f.a.manager.formation = &f.a.group;
    f.a.move.modifiers.extra_moves = 1;
    check(a.GetCanAttackAfterMoving(), "extra movement allows attack after moving");
    f.a.move.move_after_attacking = -1;
    check(!a.GetCanMoveAfterAttacking(), "negative move-after-attack");
    f.a.move.move_after_attacking = 1;
    check(a.GetCanMoveAfterAttacking(), "positive move-after-attack");
    check(a.GetAttacksRemaining() == 1 && a.ChangeAttacksRemaining(3) &&
          a.GetAttacksRemaining() == 4 && a.ChangeAttacksRemaining(-5) &&
          !a.ChangeAttacksRemaining(-1) && a.GetAttacksRemaining() == 0 &&
          f.events.size() == 2 && Hash(f.events.front().type) == 0x35597c21 &&
          f.events.front().first == 4 && f.events.back().first == 0, "attack clamp and reporting");
    f.a.move.attacks_remaining = INT32_MAX;
    check(a.ChangeAttacksRemaining(1) && !a.GetAttacksRemaining(), "wrap before clamp");
    f.a.move.remaining_q8 = 127;
    a.SyncMovesRemaining(f.a.player, f);
    check(f.a.group.formation.remaining_q8 == 127 && f.a.group.formation.has_moved,
          "formation attributes refreshed");
}

void legality() {
    Fixture f;
    auto& a = f.a.move;
    auto& d = f.d.move;
    auto& w = f.combat_world;
    auto& shooter = f.a.actor;
    auto& defender = f.d.actor;
    check(GetCombatType(&a, &d) == Type::ranged && GetCombatType(&a, &f.site) == Type::ranged &&
          GetCombatType(nullptr, &d) == Type::none && GetCombatType(nullptr, &f.site) == Type::none,
          "combat type selection");
    check(w.TestRangedAttackInto(shooter, to.x, to.y) && w.TestRangedAttackInto(shooter, f.grid.GetPlot(to)) &&
          !w.TestRangedAttackInto(shooter, nullptr) && w.CanAttackTarget(shooter, 0, &d, Type::none) &&
          !w.CanAttackTarget(shooter, -1, &d, Type::ranged) &&
          !w.CanAttackTarget(shooter, 0, static_cast<const Unit*>(nullptr), Type::ranged),
          "plot validators and player target checks");
    a.bombard_combat = 25;
    check(GetCombatType(&a, &d) == Type::melee && !w.TestRangedAttackInto(shooter, to),
          "tie falls back to melee then fails the melee strength gate");
    a.bombard_combat = 26;
    check(GetCombatType(&a, &d) == Type::bombard && GetCombatType(&a, &f.site) == Type::bombard &&
          w.TestRangedAttackInto(shooter, to), "bombard stronger");
    a.religious_strength = d.religious_strength = 10;
    check(GetCombatType(&a, &d) == Type::religious &&
          w.CanAttackTarget(shooter, defender, Type::religious), "religious pair");
    a.ranged_combat = a.bombard_combat = 0;
    check(GetCombatType(&a, &f.site) == Type::religious &&
          !w.CanAttackTarget(shooter, f.site, Type::religious), "religious district rejection");
    a.religious_strength = d.religious_strength = 0;
    check(w.CanAttackTarget(shooter, defender, Type::melee), "physical fallback");
    a.ranged_combat = 25;
    a.embarked = true;
    check(!CanFightWhileEmbarked(a, Type::ranged) && !CanFightWhileEmbarked(a, Type::bombard) &&
          CanFightWhileEmbarked(a, Type::melee) && !w.CanAttackTarget(shooter, f.site, Type::ranged),
          "embarked land");
    a.fight_while_embarked = true;
    check(CanFightWhileEmbarked(a, Type::ranged), "ability");
    a.embarked = false;
    check(!CanAttackDomain(a, 1) && CanAttackDomain(a, 2), "land domain rules");
    a.domain = 1;
    check(CanAttackDomain(a, 1) && GetCombatType(&a, &d) == Type::air &&
          w.CanAttackTarget(shooter, defender, Type::air), "air selection");
    a.bombard_combat = 26;
    check(!CanAttackDomain(a, 1), "bombard cannot hit air");
    a.domain = 2;
    d.domain = 1;
    check(!w.TestRangedAttackInto(shooter, to) && !w.CanAttackTarget(shooter, defender, Type::ranged),
          "air exclusion");
    d.domain = 2;
    d.formation_class = 2;
    check(!w.CanAttackTarget(shooter, defender, Type::bombard), "civilian");
    d.embarked = a.bypass_combat = true;
    check(w.CanAttackTarget(shooter, defender, Type::bombard), "embarked bypass");
    d.embarked = a.bypass_combat = false;
    d.formation_class = 1;
    check(w.CanAttackTarget(shooter, defender, Type::ranged), "armed single support");
    f.d.group.formation.members.push_back(2);
    check(!w.CanAttackTarget(shooter, defender, Type::ranged), "escorted support");
    f.target.district = f.site;
    check(w.TestRangedAttackInto(shooter, to) && !w.CanAttackTarget(shooter, 0, static_cast<const Site*>(nullptr), Type::ranged) &&
          w.CanAttackTarget(shooter, 0, &f.site, Type::ranged), "district priority");
    f.target.district->defensible = false;
    check(!w.TestRangedAttackInto(shooter, to), "nondefensible district falls back to unit");
    check(w.CanAttackPlayer(shooter, 0, barbarian) && !w.CanAttackPlayer(shooter, -1, 0),
          "at war and invalid players");
    std::ranges::fill(f.placement.relations.war_types, -1);
    check(!w.CanAttackPlayer(shooter, 0, barbarian), "peace and cannot declare");
    w.can_declare = [](Id, Id) { return true; };
    w.banned = [](Id owner, Hash hash) { return owner == barbarian && hash == 0x1b4d9d8f; };
    check(!w.CanAttackPlayer(shooter, 0, barbarian), "defender ban");
    w.banned = [](Id, Hash) { return false; };
    check(w.CanAttackPlayer(shooter, 0, barbarian) && !w.TestRangedAttackInto(shooter, to),
          "declaration allowed but best-defender query requires war");
}

void priority_rules() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a.move;
    auto& d = f.d.move;
    const auto allowed = [&] { return w.TestPriorityTargetAttackInto(f.a.actor, to); };
    SetBypassCombatUnits(a, true);
    check(!allowed(), "priority cannot target combat units");
    auto escort = d;
    f.defenders.insert(f.defenders.begin(), &escort);
    d.combat = f.d.unit.health.combat = 0;
    d.formation_class = 1;
    check(allowed(), "priority selects unarmed support behind a stronger escort");
    a.attacks_remaining = 0;
    check(!allowed(), "priority requires attack");
    a.attacks_remaining = 1;
    f.target.district = f.site;
    check(!allowed(), "defensible district shields the support");
    f.target.district->defensible = false;
    check(allowed(), "nondefensible enemy district");
    d.domain = 1;
    check(!allowed(), "land attack skips air");
    a.domain = 1;
    f.a.actor.target_air = true;
    check(allowed(), "air domain permitted by 0x29 flags");
    a.domain = d.domain = 2;
    a.bombard_combat = a.ranged_combat;
    check(!allowed(), "priority test uses combat type even at a tie");
    a.bombard_combat = 0;
    d.formation_class = 2;
    check(!allowed(), "unembarked civilian excluded");
    d.embarked = true;
    check(allowed(), "embarked civilian bypass");
    d.hidden_visibility = true;
    check(!allowed(), "hidden target filtered");
    d.hidden_visibility = false;
    std::ranges::fill(f.placement.relations.war_types, -1);
    w.can_declare = [](Id, Id) { return true; };
    w.banned = [](Id, Hash) { return false; };
    check(!allowed() && f.gameplay.calls == 601, "priority requires war before declaration rules");
}

void targeting() {
    Fixture f;
    auto& a = f.a;
    auto& h = f.handler;
    auto& order = f.request;
    auto allowed = [&] { return h.CanStart(a.manager, order, from, false); };
    check(allowed() && h.HasNecessaryVisionOfPlot(a.actor, from, to, 2, false), "explicit target");
    a.unit.vision.plots.clear();
    check(!allowed() && !h.HasNecessaryVisionOfPlot(a.actor, from, to, 2, false), "blocked direct sight");
    a.unit.range = 3;
    check(allowed() && h.HasNecessaryVisionOfPlot(a.actor, from, to, 3, true), "indirect fire");
    Targets out;
    h.VisitRing(a.actor, nullptr, out);
    h.VisitRing(a.actor, f.grid.GetPlot(from), out);
    check(!out.any && out.plots.empty(), "skip absent and unseen plots");
    h.VisitRing(a.actor, f.grid.GetPlot(to), out);
    check(out.any && out.types == std::vector<Hash>{0x34fec04d}, "ring target marker");
    auto& view = f.vision.EditVisibility(0);
    const auto index = f.grid.GetPlotIndex(to);
    view.SetGroupVisibilityCount(Visibility::combined, index, 0);
    view.SetGroupRevealed(Visibility::combined, index, true);
    check(!allowed(), "revealed but not visible");
    ops::Request query;
    check(h.CanStart(a.manager, query, false, nullptr) &&
          !h.CanStart(a.manager, query, false, &out) && out.any, "no result writes on empty range");
    view.SetGroupVisibilityCount(Visibility::combined, index, 1);
    check(h.CanStart(a.manager, query, false, &out) && out.plots == std::vector<Hash>{Hash(index)},
          "indirect ring enumeration");
    UnitOperations::Results results;
    query.runtime_id = order.runtime_id;
    check(a.manager.CanStart(query, {}, false, &results) && results.arrays.at(0x7341ab55) == out.plots &&
          results.arrays.at(0x257d8b5f) == out.types, "manager forwards both ranged arrays");
    a.unit.range = 2;
    check(h.CanStart(a.manager, query, false, &out) && out.plots.size() == 19 &&
          out.types.size() == 19 && std::ranges::count(out.types, 0u) == 18,
          "direct sight disk includes plots without targets");
    a.unit.vision.plots.emplace_back(index, 1);
    order.parameters->target = {23, 13};
    check(!allowed(), "distance");
    order.parameters->target = to;
    f.target.district = f.site;
    f.defenders.clear();
    order.parameters->modifiers = 16;
    check(!allowed(), "modifier 16 needs combat unit on attack layer");
    f.defenders.push_back(&f.d.move);
    check(allowed(), "modifier 16 with combat unit");
    f.defenders.clear();
    order.parameters->modifiers = 17;
    check(allowed(), "modifier comparison is equality");
    a.context.friendly_count = 2;
    check(!allowed() && h.CanStart(a.manager, order, from, true), "visible only skips stack");
    a.context.friendly_count = 1;
    a.move.remaining_q8 = 511;
    check(!allowed() && !h.CanStart(a.manager, order, from, true), "movement restriction");
    a.actor.attack_after_moving = true;
    check(allowed(), "attack after moving");
    a.move.domain = 1;
    check(!allowed(), "air excluded");
    a.move.domain = 2;
    a.move.ranged_combat = 0;
    check(!allowed(), "no ranged strength");
    a.move.bombard_combat = 8;
    check(allowed(), "bombard qualifies");
    a.manager.formation = nullptr;
    check(!allowed(), "formation required");
}

void experience() {
    Fixture f;
    auto r = f.units();
    check(CalculateExperienceEarned(r, false, false) == 3 &&
          CalculateExperienceEarned(r, true, false) == 3 &&
          CalculateExperienceEarned(r, true, true) == 4, "XP ratio and kill");
    f.a.actor.xp.general_q8 = 384;
    check(CalculateExperienceEarned(r, true, false) == 5, "two ceilings");
    f.a.xp.level = 2;
    check(CalculateExperienceEarned(r, true, true) == 1, "barbarian soft cap");
    f.a.xp.at_threshold = true;
    check(CalculateExperienceEarned(r, true, true) == 0, "already at threshold");
    f.a.xp.at_threshold = false;
    f.d.unit.health.barbarian = false;
    f.a.move.ranged_combat = 1;
    check(CalculateExperienceEarned(r, true, true) == 10, "per-combat XP cap");
    f.d.move.combat = 0;
    check(!CalculateExperienceEarned(r, false, false) && !CalculateExperienceEarned(r, true, true),
          "defenseless target");
    r = f.buildings();
    check(CalculateExperienceEarned(r, true, false) == 5, "district experience");
    f.district.free_cities = true;
    check(CalculateExperienceEarned(r, true, false) == 2, "free city soft cap before multiplier");
    f.site.owner = -1;
    check(CalculateExperienceEarned(r, true, true) == 15, "unowned district skips cap");
    r = f.units();
    r.SetUnit(Slot::attacker, nullptr);
    r.SetDistrict(Slot::attacker, &f.district);
    f.d.move.combat = 10;
    f.d.actor.xp.general_q8 = 512;
    check(CalculateExperienceEarned(r, false, true) == 2 && !CalculateExperienceEarned(r, true, false),
          "district awards a fixed defender amount");
    r = f.units();
    f.a.actor.free_cities = true;
    f.d.xp.level = 2;
    check(CalculateExperienceEarned(r, false, false) == 1, "defender early soft cap");
}

void generation() {
    Fixture f;
    auto r = f.units();
    auto& w = f.combat_world;
    f.a.unit.health.damage = 50;
    f.a.unit.health.combat_adjacency = f.d.unit.health.combat_adjacency = true;
    f.d.unit.operations.fortify_turns = 1;
    w.modifiers = [](const auto&) {
        Combat::MeleeContext c;
        c.river_crossing = true;
        c.adjacent_to_defender = {{0, 7, true, false, false}, {63, 8, true, false, false}};
        return c;
    };
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -5 * 256 && r.defense.strength.modifier_q8 == 3 * 256 &&
          r.attack.damage_to == 0 && r.attack.final_damage_to == 0 && !r.retaliates && !r.advances &&
          r.defense.damage_to == 27 && f.gameplay.calls == 601, "average damage omits melee bonuses");
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(def), {}};
    using Strength = GameEffects::Effects::AdjustUnitCombatStrength;
    GameEffects::Factories::EffectFactory<Strength> factory;
    def->arguments = {{"Type", "RANGED"}, {"Amount", "16"}};
    auto ranged = std::static_pointer_cast<Strength>(factory.Create(params));
    check(ranged && ranged->Apply(&f.a.unit), "ranged modifier applied");
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.base_q8 == 41 * 256 && r.defense.xp == 4 && ranged->Remove(&f.a.unit),
          "ranged damage and defender experience use the modified strength");
    f.d.move.domain = 0;
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -22 * 256, "ranged vs naval penalty");
    f.d.move.domain = 2;
    f.a.move.bombard_combat = 40;
    def->arguments = {{"Type", "BOMBARD"}, {"Amount", "2"}};
    auto bombard = std::static_pointer_cast<Strength>(factory.Create(params));
    check(bombard && bombard->Apply(&f.a.unit), "bombard modifier applied");
    w.GenerateBombardUnitVsUnitCombatResults(r, nullptr);
    check(r.type == Type::bombard && r.attack.strength.base_q8 == 42 * 256 &&
          r.attack.strength.modifier_q8 == -22 * 256 && r.defense.damage_to == 27,
          "bombard vs land penalty");
    check(bombard->Remove(&f.a.unit), "bombard modifier removed");
    f.a.move.bombard_combat = 42;
    f.d.unit.health.damage = 90;
    f.d.actor.retreat_when_killed = true;
    w.find_retreat = [](Actor&, bool test) { check(test, "test retreat"); return from; };
    check(w.GenerateCombatResults(r, nullptr) && r.defense.GetFlag(0) && r.defense.damage_to == 9 &&
          r.defense.final_damage_to == 99 && r.attack.xp == 3, "retreat adjustment follows XP");
    r.type = Type::none;
    check(w.GenerateCombatResults(r, nullptr) && r.type == Type::bombard, "infer stronger bombard");
    r.type = Type(123);
    check(!w.GenerateCombatResults(r, nullptr), "reject unknown result types");
    f.d.move.combat = 0;
    w.GenerateBombardUnitVsUnitCombatResults(r, &f.gameplay);
    check(r.defense.damage_to == 65 && f.gameplay.calls == 601, "no draw for base zero");
    w.modifiers = [](const auto&) {
        Combat::MeleeContext c;
        c.other_attack_q8 = 128;
        return c;
    };
    f.a.unit.health.damage = 0;
    f.d.unit.health.max_damage = 65538;
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.GetStrengthModifier(Slot::attacker) == 1 && r.defense.GetMaxHitPoints() == 2,
          "round modifier after the roll and store signed member words");
}

void member_bindings() {
    Fixture f;
    GameCore::Combat::Results r;
    for (Slot slot : {Slot::attacker, Slot::defender, Slot::interceptor, Slot::anti_air}) {
        r.SetUnit(slot, &f.a.actor);
        auto& m = *r.EditCombatMember(slot);
        check(r.GetUnit(slot) == &f.a.actor && m.GetUnitID() == ComponentID{PlayerTypes(0), archer, ComponentID::UNIT} &&
              r.GetLocation(slot) == from && !r.GetDistrict(slot), "unit binding copies component and location");
        f.a.unit.operations.location = to;
        check(r.GetLocation(slot) == from, "member location survives unit movement");
        f.a.unit.operations.location = from;
        m.SetExperience(12);
        m.SetFlag(0, true);
        r.SetDistrict(slot, &f.district);
        check(r.GetUnit(slot) == &f.a.actor && r.GetDistrict(slot) == &f.district &&
              m.GetDistrictID() == ComponentID{PlayerTypes(barbarian), 8, ComponentID::DISTRICT} && r.GetLocation(slot) == to &&
              m.GetExperience() == 12 && m.GetFlag(0), "district binding updates only its pointer and identity");
        f.site.owner = 1;
        f.district.location = from;
        check(m.GetPlayer() == barbarian && m.GetLocation() == to, "district snapshot survives owner change");
        f.site.owner = barbarian;
        f.district.location = to;
        r.SetDistrict(slot, nullptr);
        check(!r.GetDistrict(slot) && r.GetUnit(slot) == &f.a.actor && !m.IsValid() &&
              m.GetLocation() == PlotCoord::Default(), "clearing a district resets shared identity");
        r.SetUnit(slot, &f.d.actor);
        check(m.GetUnitID() == ComponentID{PlayerTypes(barbarian), warrior, ComponentID::UNIT}, "unit replacement");
    }
    r.SetDamageTo(Slot::anti_air, 43);
    r.ClearSupportMembers();
    check(!r.GetUnit(Slot::anti_air) && !r.GetUnit(Slot::interceptor) &&
          r.GetUnit(Slot::attacker) == &f.d.actor && r.GetUnit(Slot::defender) == &f.d.actor &&
          !r.anti_air.hit.IsValid() && !r.interceptor.hit.IsValid() &&
          r.GetLocation(Slot::interceptor) == PlotCoord::Default() &&
          r.GetDamageTo(Slot::anti_air) == 43 && r.GetExperience(Slot::interceptor) == 12 &&
          r.anti_air.hit.GetFlag(0), "clear only borrowed support pointers, IDs and locations");
    auto copy = r;
    copy.SetUnit(Slot::defender, nullptr);
    check(!copy.defense.IsValid() && r.defense.IsValid() && f.gameplay.calls == 601,
          "copies own member state and binding uses no gameplay draws");
}

void versus_type() {
    Fixture f;
    GameCore::Combat::Results r;
    check(r.GetVersusType() == 0xc6867715, "no attacking member");
    r.SetDistrict(Slot::attacker, &f.district);
    check(r.GetVersusType() == 0xad159255, "district versus plot");
    r.SetUnit(Slot::defender, &f.d.actor);
    check(r.GetVersusType() == 0x068286ea, "district versus unit");
    r.SetDistrict(Slot::defender, &f.district);
    check(r.GetVersusType() == 0xc24a4f19, "district defender wins priority");
    r.SetUnit(Slot::attacker, &f.a.actor);
    check(r.GetVersusType() == 0xc2f3d823, "unit attacker wins priority");
    r.SetDistrict(Slot::defender, nullptr);
    check(r.GetVersusType() == 0x58e7998b, "unit versus unit");
    r.SetUnit(Slot::defender, nullptr);
    check(r.GetVersusType() == 0xadac056f, "unit versus plot");
}

void dispatch() {
    Fixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r;
    check(!w.GenerateRangedCombatResults(nullptr, nullptr) &&
          !w.GenerateBombardCombatResults(&r, nullptr) &&
          !w.GenerateCombatResults(Type::ranged, nullptr, &f.d.actor, r) &&
          !w.GenerateCombatResults(Type::ranged, nullptr, &f.district, r), "missing members");
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.d.actor, r) && r.location == to &&
          r.defense.damage_to == 29 && r.defender == &f.d.actor, "target position from unit");
    r.location = from;
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.d.actor, r) && r.location == from,
          "preserve an explicit result location");
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.district, r) &&
          r.location == to && !r.defender && r.district == &f.district, "district overwrites location");
    check(w.GenerateRangedCombatResults(&r, nullptr) && r.type == Type::ranged,
          "district ranged dispatch");
    f.a.move.bombard_combat = 30;
    check(w.GenerateBombardCombatResults(&r, nullptr) && r.type == Type::bombard && r.defense.outer == 44,
          "district bombard dispatch");
    w.ResolveRangedCombat(r);
    check(f.wall == 44 && !f.d.unit.health.damage, "district resolution");
    r = f.units();
    check(w.GenerateBombardCombatResults(&r, nullptr) && r.type == Type::bombard &&
          w.GenerateRangedCombatResults(&r, nullptr) && r.type == Type::ranged,
          "unit dispatch");
    w.ResolveRangedCombat(r);
    check(f.d.unit.health.damage == 36, "unit resolution");
}

void resolution() {
    Fixture f;
    auto& w = f.combat_world;
    auto r = f.units();
    auto& a = f.a;
    auto& d = f.d;
    a.unit.operations.queue.emplace_back(f.request);
    d.unit.operations.queue.emplace_back(f.request);
    a.move.can_heal_after_action = true;
    r.defense.damage_to = 12;
    r.attack.xp = 5;
    r.defense.xp = 3;
    w.ResolveRangedUnitVsUnitCombat(r);
    check(f.stages == std::vector<Stage>{Stage::multiplayer_notice}, "multiplayer nonlethal notice");
    f.stages.clear();
    f.config.game_mode = 0xe9685ee7;
    check(a.unit.operations.queue.empty() && d.unit.operations.queue.empty() &&
          a.move.eligible_to_heal && a.unit.health.eligible_to_heal &&
          d.unit.health.damage == 12 && a.xp.points == 5 && !d.xp.points &&
          f.awards == std::vector<std::pair<Id, Id>>{{63, 3}, {0, 5}}, "damage, XP and cleanup");
    a.move.attacks_remaining = 2;
    a.actor.force_retreat = true;
    d.move.activity = Fortify::sentry;
    w.ResolveCombat(r);
    check(a.move.attacks_remaining == 1 && a.move.remaining_q8 == 512 && d.move.activity == ops::awake &&
          f.stages == std::vector<Stage>{Stage::force_retreat, Stage::post_combat,
              Stage::weariness, Stage::stats, Stage::game_signal, Stage::player_signal},
          "multiple attacks, forced retreat and sentry wake");
    a.move.move_after_attacking = 1;
    w.ResolveCombat(r);
    check(!a.move.attacks_remaining && a.move.remaining_q8 == 512, "move after last attack");
    r.defense.damage_to = 100;
    w.capture_allowed = [](const auto&) { return true; };
    w.try_capture = [](const auto&) { return 1; };
    f.stages.clear();
    w.ResolveRangedUnitVsUnitCombat(r);
    check(f.kills == 1 && f.stages == std::vector<Stage>{Stage::propose_melee, Stage::forget_melee},
          "capture suppresses death report");
}

void district_modifiers() {
    Fixture f;
    auto& a = f.a.unit.health;
    auto& district = f.district;
    GameEffects::CombatProposals proposals;
    Combat::MeleeContext context;
    context.type = Combat::CombatType::ranged;
    context.proposals = &proposals;
    context.plot_defense = 4;
    context.bonus = [](Combat::Bonus kind, const auto&, const auto& other, auto type, bool attacking) {
        check(attacking && other.owner == barbarian && kind != Combat::Bonus::city &&
              type == Combat::CombatType::ranged, "district-specific query order");
        return kind == Combat::Bonus::territory ? -256 : 0;
    };
    a.ChangeCombatBonusAgainstDistrict(5);
    a.ChangeVersusBarbarian(1);
    a.damage = 50;
    district.barbarian = true;
    f.hp = 50;
    district.garrison_reduction_percent = 50;
    const auto* plot = f.grid.GetPlot(to);
    std::vector<const GameCore::Map::IInstance::Plot*> seen;
    proposals.proposed = [&](auto, auto& info) {
        seen.push_back(info.plot);
        info.attack = 2;
        info.defense = -3;
    };
    check(Combat::GetAttackStrengthModifier(a, district, false, plot, context) == -15 * 256 &&
          Combat::GetDefenseStrengthModifier(district, a, context, proposals) == -64 &&
          seen == std::vector<const GameCore::Map::IInstance::Plot*>{plot, nullptr} && proposals.GetCollection().empty(),
          "distinct target and null-plot district wrappers");
    check(Combat::GetAttackStrengthModifier(a, district, true, context) == 0 &&
          Combat::GetDefenseStrengthModifier(district, a, context) == 704,
          "penalty exemption, fractional garrison wounds");
    a.domain = 0;
    check(!Combat::GetAttackStrengthModifier(a, district, false, context), "sea attacker exemption");
    a.domain = 2;
    f.damage.garrison_max = 0;
    check(!Combat::GetDefenseStrengthModifier(district, a, context), "no maximum skips terrain");
    f.damage.garrison_max = 200;
    f.game.players[0].era = f.game.players[barbarian].era = 2;
    f.grants.State(barbarian).max_melee = 35;
    GameCore::District::Combat state{200};
    CityDefenses defenses;
    CityRangeAttack::District strike{{barbarian, 8}, to, f.city, state, defenses, 2, true};
    CityRangeAttack::DistrictStrength live{f.grants, f.placement};
    strike.strength = &live;
    f.city.EditCombat().ChangeInnerDefenseStrengthModifier(1);
    district.strike = &strike;
    f.combat_world.proposals = &proposals;
    f.combat_world.modifiers = [&](const auto&) { return context; };
    auto r = f.buildings();
    f.combat_world.GenerateRangedUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -15 * 256 && r.defense.strength.base_q8 == 25 * 256 &&
          r.defense.strength.modifier_q8 == 0 && seen.size() == 3 && seen.back() == plot &&
          proposals.GetCollection().empty(), "one shared proposal and live district base, garrison and inner strength");
}

void tactical_assignment(GameCore::AI::GlobalAi* batch = nullptr, bool bombard = false) {
    namespace AI = GameCore::AI;
    using Rules = GameCore::Rules::Players::Shared::Instance;
    Fixture f;
    auto& game = f.game;
    game.operations = &f.registry;
    game.grants = &f.grants;
    game.players[barbarian].id = barbarian;
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    f.config.slots[0].level = Religion::minor_level;
    f.config.slots[barbarian].level = Initialization::barbarian;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    GameCore::Definition::TargetTypeCollection types;
    for (auto* name : {"TARGET_CIVILIAN_UNIT", "TARGET_TRADER", "TARGET_RELIGIOUS_CIVILIAN",
                       "TARGET_LOW_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    targets.targetTypes = &types;
    owner.external_targets = &targets;
    AI::AiTarget victim;
    victim.TargetType = AI::AiTargetType{3};
    victim.TargetId = UnitLifetime::GetComponentID(f.d.unit);
    victim.Location = to;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    list.push_back(victim);
    AI::Tactical tactical;
    owner.m_pkTacticalAI = &tactical;
    constexpr Hash second = 0x10003, third = 0x10004;
    constexpr PlotCoord flank{19, 12}, rear{19, 13};
    auto& a = f.a;
    Participant b{f.grants.State(0), 0, second, flank, f.promotions, f};
    Participant c{f.grants.State(0), 0, third, rear, f.promotions, f};
    Rules right{f.grid, b.group.formation, b.player.units, 0, 0};
    Rules reserve{f.grid, c.group.formation, c.player.units, 0, 0};
    f.combat_world.actor = [&](const auto& u) -> Actor& {
        if (&u == &b.move) return b.actor;
        if (&u == &c.move) return c.actor;
        return &u == &a.move ? a.actor : f.d.actor;
    };
    f.combat_world.placement = [&](const Actor& actor) -> const Rules& {
        if (&actor == &b.actor) return right;
        if (&actor == &c.actor) return reserve;
        return f.placement;
    };
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.grid.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 0, f.grid);
    AI::Planning::Instance firstPlan, secondPlan, thirdPlan;
    const auto bind = [&](Participant& actor, Rules& rules, AI::Planning::Instance& planner) {
        rules.definitions[0].formation_class_hash = 99;
        rules.players = f.placement.players;
        rules.relations = f.placement.relations;
        rules.visible = f.placement.visible;
        rules.hidden_visible = f.placement.hidden_visible;
        actor.context.map = &f.grid;
        actor.context.player_human = actor.context.unit_human = false;
        actor.context.visible_to_owner = [](auto&) { return true; };
        actor.unit.attack_after_moving = true;
        actor.group.formation.domain = 2;
        actor.move.attacks_remaining = 1;
        actor.unit.health.combat = actor.move.combat = 15;
        actor.move.ranged_combat = 25;
        if (&actor != &a) actor.unit.vision.plots.emplace_back(f.grid.GetPlotIndex(to), 1);
        f.grants.occupants.AddUnit({PlayerTypes(0), actor.unit.id, ComponentID::UNIT}, actor.unit.GetLocation(), 0, f.grid);
        planner.bindPlacement(actor.unit, f.grants, rules, plots);
        planner.Initialize(&actor.unit, targets, 0);
        planner.Execute();
        actor.unit.SetAiPlanner(&planner);
    };
    bind(a, f.placement, firstPlan);
    bind(b, right, secondPlan);
    bind(c, reserve, thirdPlan);
    if (batch) {
        // Search two active formations and one skipped slot with a two-finder limit.
        using GameCore::Context::Globals;
        GameCore::Game::Instance active;
        active.global_ai = batch;
        struct RestoreGame {
            GameCore::Game::Instance* previous;
            ~RestoreGame() { Globals::ms_pkCurrentGame = previous; }
        } restore{std::exchange(Globals::ms_pkCurrentGame, &active)};
        owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        f.config.slots[0].status = 1;
        c.unit.operations.delayed_death = true;
        GameCore::Formation::Movement pool{{false, true}};
        pool.Initialize(f.grid);
        AI::Planning::Manager planning;
        planning.bindUnit = [&](auto& planner, auto& unit) {
            auto& rules = &unit == &a.unit ? f.placement : &unit == &b.unit ? right : reserve;
            unit.range = 1;
            planner.bindPlacement(unit, f.grants, rules, plots);
            planner.bindSearch(pool, f.vision.GetVisibility(0), {1, 2, 1, 2});
        };
        std::vector<Hash> previews;
        auto lookup = f.combat_world.actor;
        f.combat_world.actor = [&](const auto& moving) -> Actor& {
            check(game.game_state_locks == 1 && !batch->AreJobsRunning(),
                  "combat runs under the game lock after the movement join");
            if (&moving == &a.move || &moving == &b.move)
                previews.push_back(&moving == &a.move ? archer : second);
            return lookup(moving);
        };
        const auto seed = f.gameplay.GetSeed();
        planning.Initialize(&owner);
        planning.DoTurnActivate(AI::Control::ControlPriority{3}, true);
        const auto results = [&] {
            std::vector<std::tuple<Hash, PlotCoord, int, int, int, int, int, bool>> values;
            for (auto* actor : {&a, &b}) {
                const auto* planner = actor->unit.GetAiPlanner();
                const auto* info = planner->TargetInfo(victim.TargetId, victim.TargetType);
                check(info && info->NumAttackPositions && info->ExpectedDamage[0] > 0,
                      "reachable city-state ranged attacks have damage previews");
                for (int i = 0; i < info->NumAttackPositions; ++i)
                    values.emplace_back(actor->unit.id, info->AttackPositions[i],
                        info->AttackTurn[i], info->ExpectedDamage[i], info->ExpectedSelfDamage[i],
                        info->ExpectedReturnDamage[i], info->ExpectedTargetReturnDamage[i], info->IsKillAttack[i]);
            }
            check(!c.unit.GetAiPlanner()->size() && !game.game_state_locks && !batch->AreJobsRunning() &&
                  f.gameplay.GetSeed() == seed && f.gameplay.GetCallCount() == 601,
                  "delayed unit skipped and preview leaves locks and gameplay RNG unchanged");
            return values;
        };
        const auto serial = results();
        const auto order = std::exchange(previews, {});
        pool.SetMaxPathFinders(2);
        pool.Initialize(f.grid);
        planning.OnWarDeclared();
        check(results() == serial && order == previews && !order.empty() && order.front() == archer &&
              order.back() == second, "batched searches preserve attack slots, damage and roster order");
        planning.Uninitialize();
        f.combat_world.actor = std::move(lookup);
        return;
    }
    const auto preview = [&](Participant& actor, PlotCoord point) {
        auto& planner = *actor.unit.ai_planner;
        planner.Reinitialize(targets, 0);
        planner.AddReachablePosition(point, actor.unit.GetLocation(), 1, FixedPointT<8>{1}, true);
        planner.DoCombatSimulations();
        const auto* info = planner.TargetInfo(victim.TargetId, victim.TargetType);
        check(info && info->NumAttackPositions == 1 && info->AttackTurn[0] == 1 &&
              info->ExpectedDamage[0] > 0, "one live attack preview per unit");
        return info->ExpectedDamage[0];
    };
    tactical.bindTurn(owner, {archer, second, third});
    AI::Tactical::UnitList units;
    units.push_back(&a.unit);
    units.push_back(&b.unit);
    AI::CombatOrderVector orders;
    const auto plan = [&] { tactical.PlanCombatMoves(units, list, orders, false, true); };
    // Two targets are in range of both positions. Only the second position
    // can attack this turn. Moving the allocation must release the first.
    {
        constexpr PlotCoord weakPosition{17, 12}, approach{17, 13};
        Participant weak{f.grants.State(barbarian), barbarian, 0x10001, weakPosition, f.promotions, f};
        weak.move.combat = weak.unit.health.combat = 5;
        auto enemy = victim;
        enemy.Location = weakPosition;
        enemy.TargetId = UnitLifetime::GetComponentID(weak.unit);
        list.push_back(enemy);
        f.grants.occupants.AddUnit(enemy.TargetId, weakPosition, 0, f.grid);
        auto previous = f.combat_world.actor;
        f.combat_world.actor = [&](const auto& moving) -> Actor& {
            return &moving == &weak.move ? weak.actor : previous(moving);
        };
        firstPlan.Reinitialize(targets, 0);
        firstPlan.AddReachablePosition(from, from, 2, FixedPointT<8>{1}, true);
        firstPlan.AddReachablePosition(approach, from, 1, FixedPointT<8>{1}, true);
        firstPlan.DoCombatSimulations();
        const auto* low = firstPlan.TargetInfo(enemy.TargetId, enemy.TargetType);
        const auto* high = firstPlan.TargetInfo(victim.TargetId, victim.TargetType);
        check(low && high && low->NumAttackPositions == 2 && high->NumAttackPositions == 2 &&
              low->ExpectedDamage[0] > high->ExpectedDamage[0] && low->ExpectedDamage[0] == low->ExpectedDamage[1],
              "two live targets with different defense and two attack positions");
        units.resize(1);
        // At 0x21a23b1 the already assigned target returns its score without
        // storing it on the new plot. Only earlier candidates have cached
        // profit there. The assignment comparator (0x21a2a80) keeps the first tie.
        plan();
        check(orders.size() == 1 && orders[0].MovePosition == approach && orders[0].AttackPosition == to,
              "reassignment uses the first target's cached profit on the new plot");
        std::swap(*list.begin(), *(list.begin() + 1));
        plan();
        check(orders.size() == 1 && orders[0].MovePosition == approach && orders[0].AttackPosition == weakPosition,
              "the higher damage target listed first wins the zero-profit tie on reassignment");
        Participant blocker{f.grants.State(1), 1, 0x10000, approach, f.promotions, f};
        const auto key = UnitLifetime::GetComponentID(blocker.unit);
        f.grants.occupants.AddUnit(key, approach, 0, f.grid);
        f.processor.players[1].valid = true;
        plan();
        check(orders[0].MovePosition == from && !orders[0].AttackPosition.IsValid(),
              "a same-class occupant limits the unit to the later attack");
        f.processor.players[1].valid = false;
        plan();
        check(orders[0].MovePosition == approach && orders[0].AttackPosition == weakPosition,
              "an invalid player's remaining map entry cannot block an attack");
        f.grants.occupants.RemoveUnit(key, approach, 0);
        units.push_back(&b.unit);
        f.combat_world.actor = std::move(previous);
        f.grants.occupants.RemoveUnit(enemy.TargetId, weakPosition, 0);
        list.clear();
        list.push_back(victim);
    }
    list.begin()->TargetType = AI::AiTargetType{1};
    f.d.unit.health.damage = 9;
    firstPlan.Reinitialize(targets, 0);
    firstPlan.AddReachablePosition(to, from, 1, FixedPointT<8>{1}, true);
    firstPlan.DoCombatSimulations();
    const auto* trader = firstPlan.TargetInfo(victim.TargetId, AI::AiTargetType{1});
    check(trader && trader->NumAttackPositions == 1 && trader->ExpectedDamage[0] == 136 &&
          trader->IsKillAttack[0] && firstPlan.HasPotentialKill(), "trader contact records a potential kill");
    plan();
    check(orders[0].MovePosition == to && orders[0].TargetMustBePlundered && orders[0].TargetMustBeCaptured &&
          !orders[0].TargetIsReligious, "the target itself does not block contact");
    f.d.unit.health.damage = 0;
    list.begin()->TargetType = victim.TargetType;
    const auto damage = preview(a, from);
    check(preview(b, from) == damage, "equal damage on a contested tile");
    plan();
    check(orders.size() == 2 && orders[0].SourceUnit.GetID() == archer && orders[0].MovePosition == from &&
          orders[1].MoveIndex == -1, "equal profit keeps first candidate and leaves the loser unassigned");
    preview(b, flank);
    plan();
    check(orders[0].SourceUnit.GetID() == second && orders[1].SourceUnit.GetID() == archer,
          "stationary orders break equal damage by full unit ID");
    units.push_back(&c.unit);
    preview(a, flank);
    preview(b, rear);
    preview(c, from);
    plan();
    check(orders.size() == 3 && orders[0].SourceUnit.GetID() == archer &&
          orders[1].SourceUnit.GetID() == third && orders[2].SourceUnit.GetID() == second,
          "three-way dependency merges the right pair before comparing the first unit");
    units.resize(2);
    preview(b, from);
    b.move.remaining_q8 = 0;
    plan();
    check(orders[0].MoveIndex == -1 && orders[1].MoveIndex == -1,
          "exhausted friendly occupant prevents a swap");
    b.move.remaining_q8 = 512;
    if (bombard) {
        b.move.bombard_combat = 30;
        preview(b, from);
    }
    plan();
    check(orders[0].SourceUnit.GetID() == archer && orders[0].CurrentPosition == from &&
          orders[0].MovePosition == flank && orders[1].SourceUnit.GetID() == second &&
          orders[1].CurrentPosition == flank && orders[1].MovePosition == from &&
          orders[0].AttackPosition == to && orders[1].AttackPosition == to && f.gameplay.calls == 601,
          "reciprocal moves retain input order and planning consumes no draws");

    std::vector<Hash> placements;
    GameCore::Pathfinder::TwoLayer leftPath{{44, 26, true, false}, {false, true}};
    GameCore::Pathfinder::TwoLayer rightPath{{44, 26, true, false}, {false, true}};
    ops::MoveServices leftMoves{a.player, f.grants.reports}, rightMoves{b.player, f.grants.reports};
    const auto movement = [&](Participant& actor, Rules& rules, ops::MoveServices& moves,
                              GameCore::Pathfinder::TwoLayer& finder) {
        actor.manager.moves = &moves;
        moves.finder = &finder;
        moves.BindPlacement(rules);
        moves.edge = [&](PlotCoord x, PlotCoord y) {
            return GameCore::Rules::Movement::Instance{{1, 2, 2, 2}, {44, 26, true, false},
                rules.plot(x), rules.plot(y), {}, false, false, false, {}};
        };
        moves.children = [](auto&) { return std::vector<ops::Child>{}; };
        auto& q = finder.path.queries;
        q.edge = moves.edge;
        q.is_automated = [](auto) { return false; };
        q.canyon = q.hills = [](auto) { return false; };
        q.revealed = [](auto) { return true; };
        q.adjacent_nonrevealed = [](auto) { return 0; };
        q.feature = [](auto) { return std::nullopt; };
        auto& effects = moves.ordinary;
        effects.remove = [&](auto& m, auto p) { f.grants.occupants.RemoveUnit({PlayerTypes(0), m.context.unit_id, ComponentID::UNIT}, p, 0); };
        effects.add = [&](auto& m, auto p) { f.grants.occupants.AddUnit({PlayerTypes(0), m.context.unit_id, ComponentID::UNIT}, p, 0, f.grid); };
        effects.report_move = [&](auto& m, auto) { placements.push_back(m.context.unit_id); };
        effects.update_sight = effects.improvement_moved = [](auto&, auto) {};
        effects.aftermath = [](auto&, auto, auto) {};
        effects.fortification_grants = [](auto) { return std::vector<Id>{}; };
    };
    movement(a, f.placement, leftMoves, leftPath);
    movement(b, right, rightMoves, rightPath);
    MovementOperations::World world{{}, [&](const auto& manager) -> const Rules& {
        return *manager.moves->placement_rules;
    }, [&](const auto& unit) { return &f.combat_world.actor(unit).orders; }, 1};
    check(GameCore::Unit::Operations::SwapUnits::Register(f.registry, world), "register swap");
    f.registry.Bind(a.context);
    f.registry.Bind(b.context);
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& u) -> auto& {
        return f.combat_world.actor(a.player.units.at(u.GetID())).orders;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;
    std::vector<Hash> shots;
    auto onCombat = game.GetSignals().combat_occurred.Subscribe([&](const GameCore::Combat::Results& result) {
        shots.push_back(result.GetUnit(Slot::attacker)->orders.context.unit_id);
    });
    tactical.ExecuteAttack(orders);
    const auto first = bombard ? second : archer, last = bombard ? archer : second;
    check(shots == std::vector<Hash>{first, last}, "bombard pass precedes ordinary ranged attacks");
    check(placements == std::vector<Hash>{archer, second} && a.unit.GetLocation() == flank &&
          b.unit.GetLocation() == from && a.unit.GetLocationLayer(f.grants.occupants) == 0 &&
          b.unit.GetLocationLayer(f.grants.occupants) == 0, "one swap exchanges both live occupants");
    check(!a.move.CanMove() && !b.move.CanMove() && !a.move.attacks_remaining && !b.move.attacks_remaining &&
          a.unit.HasProcessedTurn() && b.unit.HasProcessedTurn() && !c.unit.HasProcessedTurn() &&
          tactical.usedUnits() == GameCore::IdList{first, last, archer, second} &&
          f.d.unit.health.damage > 29 && f.gameplay.calls == 603 && f.gameplay.seed == 0x327884b0,
          "the final pass revisits both spent attackers in movement order");
    game.commands = nullptr;
    owner.m_pkTacticalAI = nullptr;
    owner.external_targets = nullptr;
    for (auto* actor : {&a, &b, &c}) actor->unit.SetAiPlanner(nullptr);
}

void attack_targets() {
    GameCore::AI::TargetList source;
    GameCore::AI::AiTarget target;
    for (int n : {3, 1, 2, 3}) {
        target.TargetPriority = n;
        source.push_back(target);
    }
    auto filtered = source.Filter([](auto& t) {
        t.TargetRange = 7;
        return t.TargetPriority >= 2;
    });
    auto* first = filtered.begin();
    GameCore::AI::TargetList moved(std::move(filtered));
    check(!filtered.size() && moved.begin() == first && moved.size() == 3 && first[0].TargetPriority == 3 &&
          first[1].TargetPriority == 2 && first[2].TargetPriority == 3 && first->TargetRange == 7 &&
          source.begin()->TargetRange != 7, "filter tests copies, preserving order and duplicates");
    auto& assigned = (source = std::move(moved));
    check(&assigned == &source && !moved.size() && source.begin() == first && source.size() == 3,
          "target assignment transfers storage and replaces the old entries");
    source = std::move(assigned);
    check(source.begin() == first && source.size() == 3, "target self move leaves storage intact");
}

void naval_superiority() {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    static_assert(sizeof(BT::NavalChooseTargetData) == 40 &&
                  offsetof(BT::NavalChooseTargetData, ActualDomain) == 32 &&
                  offsetof(BT::NavalChooseTargetData, FoundValidTarget) == 36);

    Fixture f;
    auto& game = f.game;
    game.operations = &f.registry;
    game.grants = &f.grants;
    game.players[barbarian].id = barbarian;
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    auto& config = f.config.slots[0];
    config.status = 1;
    config.level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    GameCore::Definition::TargetTypeCollection types;
    for (auto* name : {"TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_CIVILIAN_UNIT", "TARGET_TRADER",
                       "TARGET_RELIGIOUS_CIVILIAN", "TARGET_LOW_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT",
                       "TARGET_NAVAL_SUPERIORITY"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    targets.targetTypes = &types;
    targets.relations = &f.placement.relations;
    owner.external_targets = &targets;
    f.cities.plots.resize(f.grid.GetPlotCount());
    auto& map = f.arena;
    game.map_instance = &map;
    DistrictConstruction::World sites{f.arenaLand, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, f.placement};
    targets.UpdateKnowledgeBase({}, owner, sites, strength);
    AI::Military military;
    AI::Control::Manager control;
    AI::Tactical tactical;
    owner.military_ai = &military;
    owner.ai_control = &control;
    owner.m_pkTacticalAI = &tactical;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    BT::Manager manager;
    manager.Initialize(&owner);
    owner.behavior_trees = &manager;
    auto* tree = manager.CreateBehaviorTree("Naval Superiority Tree", "Naval Superiority", nullptr, nullptr);
    check(tree && tree->nodeCount() == 15 && tree->definitions()[14].NodeType == BT::NODE_TYPE::NT_NAVAL_PATROL,
          "stock naval tree loads through its patrol leaf");
    tree->AddToAiControl(owner, AI::Control::ControlPriority{2});
    auto& decorator = tree->editDefinitions()[9];
    auto& pillage = tree->editDefinitions()[13];
    auto& decision = tree->editDecisions()[9];
    auto& state = decorator.Data.get<BT::NavalChooseTargetData>();
    decorator.Data.SyncNodeData(decorator.NodeType, manager.EditBlackboard());
    pillage.Data.SyncNodeData(pillage.NodeType, manager.EditBlackboard());
    check(state.DomainString.Get() && *state.DomainString.Get() == "DOMAIN_SEA" &&
          state.FailIfNoTarget.Get() && !*state.FailIfNoTarget.Get() && pillage.NumSharedData == 1 &&
          *pillage.Data.get<BT::SharedData<const String::Basic>>().Get() == "No Value",
          "naval decorator defaults and unused stock pillage string survive prototype copy");
    const auto choose = [&] { return tree->UpdateNode(9, owner, decorator, decision); };
    const auto update = [&] { return tree->UpdateNode(13, owner, pillage, tree->editDecisions()[13]); };
    check(choose() == BT_ERROR && update() == BT_FAILURE, "operation and controlled unit required");
    auto& op = military.install(0x10003, owner);
    tree->AssignOperation(&op);
    op.editTarget().TargetType = AI::AiTargetType{6};
    auto& team = op.editTeams().emplace_back();
    op.SetTargetAndRallyPoints(from, from);
    check(choose() == BT_SUCCESS && tree->Next(9) == 13 && !state.FoundValidTarget,
          "stock no-target path skips the move and attack subtree");
    auto& fail = manager.EditBlackboard().GetList<bool>(BT::DataTypes::BOOL_DATA)->at(state.FailIfNoTarget.Index());
    fail = true;
    check(choose() == BT_FAILURE && decision.StartAt == 13, "strict no-target path fails");
    fail = false;
    const PlotCoord tied{19, 12}, far{21, 12}, land{17, 12};
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.grid.GetPlotXY(i);
    for (auto pos : {from, to, tied, far}) {
        const auto i = f.grid.GetPlotIndex(pos);
        f.tiles.plots.at(i).terrain = 1;
        f.cities.plots.at(i).water = plots[i].water = true;
    }
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    const auto append = [&](int type, PlotCoord pos) {
        AI::AiTarget target;
        target.TargetType = AI::AiTargetType(type);
        target.Location = pos;
        list.push_back(target);
    };
    const auto savedDomain = state.DomainString;
    const auto savedFail = state.FailIfNoTarget;
    state.DomainString = {};
    state.FailIfNoTarget = {};
    check(choose() == BT_FAILURE && state.ActualDomain == GameCore::DomainTypes{2},
          "unbound handles fail on miss and default to land");
    state.DomainString = savedDomain;
    state.FailIfNoTarget = savedFail;
    append(5, land);
    append(5, from);
    check(choose() == BT_SUCCESS && op.GetTargetPoint() == land, "nonzero cached domain keeps land targets");
    list.clear();
    state.ActualDomain = GameCore::DomainTypes{0};
    op.SetTargetAndRallyPoints(from, from);
    append(0, from);
    append(6, from);
    append(5, PlotCoord::Default());
    append(5, land);
    append(4, far);
    append(1, to);
    append(5, tied);
    check(choose() == BT_SUCCESS && state.FoundValidTarget && tree->Next(9) == 10 &&
          op.GetTargetPoint() == to && op.rallyPoint() == to &&
          team.m_opPositions[0] == to && team.m_opPositions[1] == to,
          "unit interval, water, nearest distance and stable first tie set both team points");
    tree->editActions()[9] = BT_SUCCESS;
    check(tree->ParentUpdate(10) == 0 && tree->actions()[9] == BT_SUCCESS, "ready child leaves parent alone");
    tree->editActions()[10] = BT_RUNNING;
    check(tree->ParentUpdate(10) == 13 && tree->actions()[9] == BT_RUNNING, "child result propagates to decorator");
    list.clear();
    check(choose() == BT_SUCCESS && state.FoundValidTarget && decision.StartAt == 13 && op.GetTargetPoint() == to,
          "later miss preserves found flag and current target");

    for (auto* ship : {&f.a, &f.d}) {
        ship->group.formation.domain = ship->move.domain = 0;
        f.grants.occupants.AddUnit(UnitLifetime::GetComponentID(ship->unit), ship->unit.GetLocation(), 0, f.grid);
    }
    f.empty.water = f.target.water = true;
    f.a.context.player_human = f.a.context.unit_human = false;
    f.a.move.attacks_remaining = 1;
    NpcUnit controlled{.controller = tree->GetControlId(), .record = &f.a.unit};
    control.units.push_back(&controlled);
    f.a.unit.SetAiController(controlled.controller);
    AI::Planning::Instance planner;
    planner.bindPlacement(f.a.unit, f.grants, f.placement, plots);
    append(4, to);
    list.begin()->TargetId = UnitLifetime::GetComponentID(f.d.unit);
    planner.Initialize(&f.a.unit, targets, 0);
    planner.Execute();
    planner.AddReachablePosition(from, from, 1, FixedPointT<8>{2}, true);
    planner.DoCombatSimulations();
    const auto* preview = planner.TargetInfo(list.begin()->TargetId, list.begin()->TargetType);
    check(preview && preview->NumAttackPositions && preview->ExpectedDamage[0] > 0, "ship has a ranged attack");
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& u) -> auto& {
        check(&u == &f.a.unit, "naval attack actor");
        return f.a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;
    tactical.bindTurn(owner, {archer});
    const auto execute = [&] { BT::NavalPillageNode::Execute(pillage.Data, *tree, manager, owner); };
    execute();
    f.a.unit.SetAiPlanner(&planner);
    f.a.unit.operations.delayed_death = true;
    check(update() == BT_FAILURE, "dying ship is excluded from control");
    execute();
    f.a.unit.operations.delayed_death = false;
    config.level = Initialization::major;
    execute();
    config.level = Religion::minor_level;
    config.status = 3;
    execute();
    config.status = 1;
    f.a.unit.range = 0;
    execute();
    f.a.unit.range = 2;
    list.begin()->TargetId = UnitLifetime::GetComponentID(f.a.unit);
    execute();
    check(f.a.move.CanMove() && !f.d.unit.health.damage && tactical.usedUnits().empty() && f.gameplay.calls == 601,
          "missing planner, death, major, human, melee and stale target do not spend a shot");
    list.begin()->TargetId = UnitLifetime::GetComponentID(f.d.unit);
    tree->editActions()[13] = update();
    check(tree->actions()[13] == BT_RUNNING, "controlled ship keeps naval pillage running");
    tree->DoGameCoreActions(tree->GetRequestPriority());
    execute();
    check(f.d.unit.health.damage == 29 && f.gameplay.calls == 602 && f.gameplay.seed == 0x0b018ff3 &&
          !f.a.move.CanMove() && f.a.unit.HasProcessedTurn() && tactical.usedUnits() == GameCore::IdList{archer, archer},
          "loaded naval pillage resolves one ranged hit and skips the spent ship");
    manager.DestroyTree(tree->GetTreeId(), UINT32_MAX);
    military.Uninitialize();
    manager.Uninitialize();
    f.a.unit.SetAiPlanner(nullptr);
    game.commands = nullptr;
    game.map_instance = nullptr;
}

enum class AttackMode { nearby, nearTarget, march, unrestricted };

void operation_units(AttackMode mode) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    Fixture f;
    auto& game = f.game;
    game.operations = &f.registry;
    game.grants = &f.grants;
    game.players[barbarian].id = barbarian;
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    auto& config = f.config.slots[0];
    config.status = 1;
    config.level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    GameCore::Definition::TargetTypeCollection types;
    for (auto* name : {"TARGET_FRIENDLY_CITY", "TARGET_CIVILIAN_UNIT", "TARGET_TRADER", "TARGET_RELIGIOUS_CIVILIAN",
                       "TARGET_LOW_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    targets.targetTypes = &types;
    targets.relations = &f.placement.relations;
    owner.external_targets = &targets;
    f.cities.plots.resize(f.grid.GetPlotCount());
    GameCore::Map::Improvement::Builder builder{f.cities, f.tiles};
    Wonders::World terrain{builder};
    DistrictConstruction::World sites{terrain, {}};
    CityRangeAttack::DistrictStrength strength{f.grants, f.placement};
    targets.UpdateKnowledgeBase({}, owner, sites, strength);
    AI::Military military;
    AI::Control::Manager control;
    AI::Tactical tactical;
    owner.military_ai = &military;
    owner.ai_control = &control;
    owner.m_pkTacticalAI = &tactical;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    BT::Manager manager;
    manager.Initialize(&owner);
    owner.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_MOVE_ATTACK, {BT::OperationAttackUnitsData{}}};
    auto& state = node.Data.get<BT::OperationAttackUnitsData>();
    const auto update = [&] { return BT::OperationAttackUnits::Update(node.Data, owner, tree); };
    const auto execute = [&] { BT::OperationAttackUnits::Execute(node.Data, tree, manager, owner); };
    check(update() == BT_FAILURE, "missing operation");
    auto& op = military.install(0x10003, owner);
    tree.AssignOperation(&op);
    state.EnemiesNear = true;
    op.editTarget().TargetType = AI::AiTargetType{4};
    check(update() == BT_SUCCESS && state.EnemiesNear, "finished operation leaves the enemy flag alone");
    op.editTarget().TargetType = AI::AiTargetType{0};
    op.editTarget().Enemy = GameCore::PlayerTypes{-1};
    op.editTarget().Location = from;
    op.editTeams().emplace_back();
    auto& team = op.editTeams().emplace_back();
    team.m_teamMembers = {UINT32_MAX, archer ^ 0x10000u};
    team.m_opPositions[1] = to;
    team.m_opPositions[4] = from;
    check(update() == BT_SUCCESS && !state.EnemiesNear, "no nearby enemies or control");
    const auto boolean = BT::DataTypes::BOOL_DATA;
    auto* flags = manager.EditBlackboard().GetList<bool>(boolean);
    state.AlwaysRunning.Initialize(flags, int(boolean), flags->emplace(true));
    check(update() == BT_RUNNING, "running without enemies");
    flags->at(state.AlwaysRunning.Index()) = false;
    op.editTeams()[0].m_hasEnemiesNear = true;
    check(update() == BT_FAILURE && state.EnemiesNear, "quiet last team does not erase an earlier enemy");
    op.editTeams()[0].m_hasEnemiesNear = false;
    check(update() == BT_SUCCESS && !state.EnemiesNear, "explicit false and a fresh scan of both teams");
    flags->at(state.AlwaysRunning.Index()) = true;
    team.m_hasEnemiesNear = true;
    check(update() == BT_FAILURE && state.EnemiesNear, "enemy requires a controlled unit");
    NpcUnit controlled{.controller = tree.GetControlId(), .record = &f.a.unit};
    control.units.push_back(&controlled);
    check(tree.UpdateNode(0, owner, node, tree.editDecisions()[0]) == BT_RUNNING, "unit attack leaf dispatch");

    f.a.context.player_human = f.a.context.unit_human = false;
    f.a.move.attacks_remaining = 1;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 0, f.grid);
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.grid.GetPlotXY(i);
    AI::Planning::Instance planner;
    planner.bindPlacement(f.a.unit, f.grants, f.placement, plots);
    AI::AiTarget victim;
    victim.TargetType = AI::AiTargetType{4};
    victim.TargetId = UnitLifetime::GetComponentID(f.d.unit);
    victim.Location = to;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    list.push_back(victim);
    planner.Initialize(&f.a.unit, targets, 0);
    planner.Execute();
    planner.AddReachablePosition(from, from, 1, FixedPointT<8>{2}, true);
    const auto* preview = planner.TargetInfo(victim.TargetId, victim.TargetType);
    check(preview && preview->NumAttackPositions == 1, "one reachable ranged position");
    planner.DoCombatSimulations();
    check(preview->ExpectedDamage[0] > 0 && !preview->ExpectedSelfDamage[0] &&
          preview->ExpectedReturnDamage[0] > 0 && preview->ExpectedTargetReturnDamage[0] > 0 &&
          f.gameplay.calls == 601, "ranged preview and melee reply consume no gameplay draws");
    f.d.unit.operations.delayed_death = true;
    planner.DoCombatSimulations();
    check(!preview->ExpectedDamage[0] && !preview->ExpectedReturnDamage[0], "dying target clears previews");
    f.d.unit.operations.delayed_death = false;
    planner.DoCombatSimulations();
    f.a.unit.SetAiPlanner(&planner);
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& u) -> auto& {
        check(&u == &f.a.unit, "unit attack actor");
        return f.a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;
    tactical.bindTurn(owner, {archer});
    config.level = Initialization::major;
    check(update() == BT_FAILURE, "major unit orders remain external");
    execute();
    config.level = Initialization::barbarian;
    config.status = 3;
    execute();
    config.status = 1;
    team.m_hasEnemiesNear = false;
    execute();
    team.m_newTeamMembers = {archer};
    f.a.unit.operations.delayed_death = true;
    execute();
    f.a.unit.operations.delayed_death = false;
    f.a.group.formation.members.push_back(9);
    execute();
    f.a.group.formation.members.pop_back();
    f.a.move.bombard_combat = 25;
    execute();
    f.a.move.bombard_combat = 0;
    auto& target = *list.begin();
    target.TargetType = AI::AiTargetType{0};
    execute();
    target.TargetType = AI::AiTargetType{6};
    execute();
    target.TargetType = victim.TargetType;
    target.Location = {from.x + 3, from.y};
    execute();
    target.Location = to;
    op.editTarget().Enemy = GameCore::PlayerTypes{1};
    execute();
    op.editTarget().Enemy = GameCore::PlayerTypes{-1};
    state.NearbyUnits.Initialize(flags, int(boolean), flags->emplace(false));
    team.m_opPositions[4] = to;
    execute();
    state.LineOfMarch.Initialize(flags, int(boolean), flags->emplace(false));
    state.NearTarget.Initialize(flags, int(boolean), flags->emplace(true));
    team.m_opPositions[1] = {to.x + 4, to.y};
    target.TargetRange = 0;
    execute();
    check(tactical.usedUnits().empty() && f.a.move.CanMove() && !f.d.unit.health.damage &&
          f.gameplay.calls == 601, "scope, readiness, formation, opponent, movement, march and radius gates");
    target.TargetRange = 1;
    f.placement.players.at(barbarian).alive = false;
    execute();
    flags->at(state.NearbyUnits.Index()) = true;
    execute();
    f.placement.players.at(barbarian).alive = true;
    check(f.a.move.CanMove() && tactical.usedUnits().empty() && f.gameplay.calls == 601,
          "stale war against a dead player fails both diplomacy filters");
    flags->at(state.NearbyUnits.Index()) = false;
    PlotYield::DistrictState center{0, true};
    if (mode == AttackMode::nearby) {
        flags->at(state.NearbyUnits.Index()) = true;
        std::ranges::fill(f.placement.relations.war_types, -1);
        execute();
        check(f.a.move.CanMove() && f.gameplay.calls == 601, "unnamed opponent requires war");
        op.editTarget().Enemy = GameCore::PlayerTypes{barbarian};
        std::ranges::fill(f.placement.relations.war_types, 0);
    } else if (mode == AttackMode::nearTarget) {
        config.level = Religion::minor_level;
    } else if (mode == AttackMode::march) {
        flags->at(state.LineOfMarch.Index()) = true;
        team.m_opPositions[1] = from;
        team.m_opPositions[4] = {from.x, from.y - 1};
        f.a.move.bombard_combat = 1;
        op.editTarget().Location.x += f.grid.GetGridWidth();
        auto& cityPlot = f.tiles.plots.at(f.grid.GetPlotIndex(from));
        cityPlot.district = &center;
        cityPlot.owner = barbarian;
        execute();
        check(f.a.move.CanMove() && f.gameplay.calls == 601, "enemy city does not free bombard units");
        cityPlot.owner = owner.id;
        team.m_opPositions[1] = {from.x, from.y - 2};
        execute();
        check(f.a.move.CanMove() && f.gameplay.calls == 601, "negative march takes priority over near target");
        team.m_opPositions[1] = to;
        team.m_hasEnemiesNear = true;
        team.m_newTeamMembers.clear();
    } else {
        flags->at(state.NearTarget.Index()) = false;
        team.m_opPositions[1] = {to.x + 6, to.y};
        f.a.move.bombard_combat = 1;
        controlled.SetAIType(4);
        target.TargetType = AI::AiTargetType{5};
    }
    state.AllowUnequalAttacks.Initialize(flags, int(boolean), flags->emplace(true));
    tree.editActions()[0] = update();
    tree.DoGameCoreActions(tree.GetRequestPriority());
    check(f.d.unit.health.damage == 29 && f.gameplay.calls == 602 && f.gameplay.seed == 0x0b018ff3 &&
          !f.a.move.CanMove() && f.a.unit.HasProcessedTurn() && tactical.usedUnits() == GameCore::IdList{archer, archer},
          "attack mode dispatch issues one ranged hit with one gameplay draw");
    check(state.EnemiesNear == team.m_hasEnemiesNear && tree.actionsTaken(),
          "tree records the final team scan and consumes the action once");
    f.a.unit.SetAiPlanner(nullptr);
    game.commands = nullptr;
    owner.m_pkTacticalAI = nullptr;
    owner.external_targets = nullptr;
}

void tactical_unit_attack(int leader, Hash level, const char* priority, bool hasAttack, bool rampage = false) {
    namespace AI = GameCore::AI;
    Fixture f;
    auto& game = f.game;
    game.operations = &f.registry;
    game.grants = &f.grants;
    game.players[barbarian].id = barbarian;
    auto& slot = f.config.slots[0];
    slot.status = 1;
    slot.level = level;
    slot.leader = GameCore::Definitions::GetLeaderDefinitions().At(leader)->GetTypeHash();
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    owner.ever_alive = true;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Control::Manager control;
    owner.ai_control = &control;
    control.owner = &owner;
    control.player = 0;
    control.players = game.player_view.storage;
    control.initialized = true;
    f.cities.plots.resize(f.grid.GetPlotCount());
    auto& map = f.arena;
    game.map_instance = &map;
    AI::InfluenceMap influence;
    influence.bindMap(f.grid).resize(f.grid.GetPlotCount());
    owner.influence_map = &influence;
    GameCore::Definition::TargetTypeCollection types;
    for (auto name : {"TARGET_CIVILIAN_UNIT", "TARGET_TRADER", "TARGET_RELIGIOUS_CIVILIAN", "TARGET_LOW_PRIORITY_UNIT",
                      "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT", "TARGET_BARBARIAN_CAMP"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    owner.external_targets = &targets;
    targets.targetTypes = &types;
    targets.relations = &f.placement.relations;
    AI::AiTarget enemy;
    enemy.TargetType = AI::AiTargetType{types.FindIndex(priority)};
    enemy.TargetId = UnitLifetime::GetComponentID(f.d.unit);
    enemy.Location = to;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    auto fallback = enemy;
    fallback.TargetType = AI::AiTargetType{types.FindIndex("TARGET_BARBARIAN_CAMP")};
    fallback.Location = from;
    if (rampage) list.push_back(fallback);
    list.push_back(enemy);
    auto& a = f.a;
    a.context.player_human = a.context.unit_human = false;
    a.move.attacks_remaining = 1;
    a.unit.range = 1;
    a.unit.ai_type = 3;
    control.trackUpgrade(a.unit);
    f.grants.experience = [&](auto& unit) -> GameCore::Unit::Experience& {
        check(&unit == &a.unit, "tactical promotion candidate");
        return a.xp;
    };
    f.grants.types.resize(1);
    f.grants.types[0].ranged = a.move.ranged_combat;
    f.grants.types[0].combat = a.move.combat;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 0, f.grid);
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.grid.GetPlotXY(i);
    AI::Planning::Instance planner;
    planner.bindPlacement(a.unit, f.grants, f.placement, plots);
    planner.Initialize(&a.unit, targets, 0);
    planner.Execute();
    // Rampage uses TargetInfo even when the ordinary priority attack cannot find a reachable plot.
    if (!rampage) planner.AddReachablePosition(from, from, 1, FixedPointT<8>{2}, false);
    planner.AddReachablePosition(from, from, 1, FixedPointT<8>{2}, true);
    planner.DoCombatSimulations();
    const auto* preview = planner.TargetInfo(enemy.TargetId, enemy.TargetType);
    check(preview && preview->NumAttackPositions == 1 && preview->ExpectedDamage[0] > 0 &&
          preview->ExpectedReturnDamage[0] > 1 && f.gameplay.calls == 601, "live tactical shot and retaliation preview");
    a.unit.SetAiPlanner(&planner);
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& unit) -> auto& {
        check(&unit == &a.unit, "tactical attack actor");
        return a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;

    AI::Tactical tactical;
    check(tactical.Initialize(&owner), "tactical scheduler initialization");
    tactical.bindTurn(owner, {archer});
    using Probe = AI::TacticalAttackTest;
    const auto* plot = map.BorrowPlot(f.grid.GetPlotIndex(to));
    if (rampage) {
        const auto* passive = planner.TargetInfo(fallback.TargetId, fallback.TargetType);
        check(passive && !passive->NumAttackPositions && Probe::find(tactical, plot, true, false).empty(),
              "rampage has a closer passive target and no ordinary ranged approach");
        list.clear();
        list.push_back(enemy);
    } else check(Probe::find(tactical, plot, false, false).empty() &&
          Probe::find(tactical, plot, true, false) == GameCore::IdList{archer}, "exact range requires ranged reach");
    if (leader == 0 && hasAttack) {
        const auto* home = map.BorrowPlot(f.grid.GetPlotIndex(from));
        Simulation::PlotYield::DistrictState district{0};
        auto& tile = f.tiles.plots.at(f.grid.GetPlotIndex(from));
        tile.district = &district;
        a.unit.range = 0;
        check(Probe::find(tactical, home, true, true).empty() &&
              Probe::find(tactical, home, true, false) == GameCore::IdList{archer},
              "positive district hit points exclude zero range and bombard only on request");
        tile.district = nullptr;
        a.unit.range = 1;

        constexpr Hash first = 0x10003, last = 0x10004;
        Participant b{f.grants.State(0), 0, first, {19, 12}, f.promotions, f};
        Participant c{f.grants.State(0), 0, last, {19, 13}, f.promotions, f};
        using Rules = GameCore::Rules::Players::Shared::Instance;
        Rules right{f.grid, b.group.formation, b.player.units, 0, 0};
        Rules rear{f.grid, c.group.formation, c.player.units, 0, 0};
        AI::Planning::Instance secondPlan, thirdPlan;
        const auto defend = [&](Participant& actor, Rules& rules, AI::Planning::Instance& plan) {
            rules.definitions = f.placement.definitions;
            rules.players = f.placement.players;
            rules.relations = f.placement.relations;
            rules.visible = f.placement.visible;
            rules.hidden_visible = f.placement.hidden_visible;
            actor.unit.ai_type = 4;
            actor.unit.range = f.grid.GetPlotDistance(actor.unit.GetLocation(), to);
            actor.move.ranged_combat = 25;
            plan.bindPlacement(actor.unit, f.grants, rules, plots);
            plan.Initialize(&actor.unit, targets, 0);
            plan.AddReachablePosition(actor.unit.GetLocation(), actor.unit.GetLocation(), 2, FixedPointT<8>{1}, false);
            actor.unit.SetAiPlanner(&plan);
        };
        defend(b, right, secondPlan);
        defend(c, rear, thirdPlan);
        tactical.bindTurn(owner, {first, last});
        check(Probe::find(tactical, plot, true, false).empty(), "defenders alone stay home");
        tactical.bindTurn(owner, {first, last, archer});
        check(Probe::find(tactical, plot, true, false) == GameCore::IdList{last, archer},
              "only the last leading defender accompanies a nondefender");
        tactical.bindTurn(owner, {archer, first, last});
        check(Probe::find(tactical, plot, true, false) == GameCore::IdList{archer, first, last},
              "trailing defenders preserve roster order");
        tactical.bindTurn(owner, {archer});
        b.unit.SetAiPlanner(nullptr);
        c.unit.SetAiPlanner(nullptr);
        // The live controller recruits the entire roster once the defender probe ends.
        for (const auto id : {first, last}) {
            a.player.formations.Destroy(a.player.formations.Find(id));
            a.player.units.erase(id);
            f.grants.State(0).units.erase(id);
        }
    }
    if (level == Initialization::free_cities) {
        list.begin()->TargetType = AI::AiTargetType{types.FindIndex("TARGET_RELIGIOUS_CIVILIAN")};
        std::ranges::fill(f.placement.relations.war_types, -1);
        Probe::attack(tactical, enemy.TargetType, false);
        check(a.move.CanMove() && !a.unit.HasProcessedTurn(), "religious targets require war");
        std::ranges::fill(f.placement.relations.war_types, 0);
        list.begin()->TargetType = enemy.TargetType;
    }
    list.begin()->Location = {to.x + 6, to.y};
    Probe::attack(tactical, enemy.TargetType, leader == 0);
    list.begin()->Location = to;
    f.d.unit.operations.delayed_death = true;
    Probe::attack(tactical, enemy.TargetType, leader == 0);
    f.d.unit.operations.delayed_death = false;
    if (leader != 0) {
        a.unit.health.damage = a.unit.health.max_damage - 1;
        Probe::attack(tactical, enemy.TargetType, false);
        a.unit.health.damage = 0;
    }
    check(a.move.CanMove() && !a.unit.HasProcessedTurn() && tactical.usedUnits().empty() &&
          !f.d.unit.health.damage && f.gameplay.calls == 601, "distance six, delayed death and lethal replies reject orders");

    // The combat order always spends the assignment, even when the live handler rejects the shot.
    a.move.attacks_remaining = hasAttack;
    std::vector<NpcUnitDefinition> definitions;
    NpcPlayer npc{0, f.tiles, definitions, {control.findUnit(archer)}};
    GameCore::Barbarian::Manager barbarians;
    if (rampage) {
        auto& view = *npc.units.front();
        view.SetAIType(4);
        view.SetBarbarianTribeIndex(0);
        f.grants.barbarians = &barbarians;
        barbarians.player = &npc;
        barbarians.improvement = 7;
        barbarians.num_camps = 1;
        auto& tribe = barbarians.tribes.emplace_back();
        tribe.index = 0;
        tribe.camp = to;
        tribe.SetAlive(true);
        tribe.rampage_target = barbarian;
        check(!Probe::rampage(tactical), "living tribe cannot rampage");
        tribe.rampage_target = -1;
        barbarians.OnImprovementDestroyed(lifetime, *f.grid.GetPlot(to), 0, 7, false);
        check(!tribe.IsAlive() && tribe.GetRampageTarget() == barbarian && a.unit.ai_type == 3 &&
              view.GetAIType() == 3 && !barbarians.num_camps, "camp loss targets the occupying owner and releases guards");
        view.SetBarbarianTribeIndex(-1);
        check(!Probe::rampage(tactical), "unaffiliated barbarian");
        view.SetBarbarianTribeIndex(0);
        a.unit.operations.delayed_death = true;
        check(!Probe::rampage(tactical), "dying barbarian");
        a.unit.operations.delayed_death = false;
        tribe.rampage_target = 1;
        check(!Probe::rampage(tactical), "unrelated owner and no clans fallback");
        tribe.rampage_target = barbarian;
        list.begin()->TargetId.SetID(0x10005);
        check(!Probe::rampage(tactical), "missing planner entry");
        list.clear();
        list.push_back(fallback);
        list.push_back(enemy);
        auto tied = enemy;
        tied.Location = {from.x + 1, from.y};
        list.push_back(tied);
        Probe::single(tactical, enemy, plot, 2, 1, true, false);
        Probe::single(tactical, enemy, plot, a.unit.health.max_damage / 2, 100, false, true);
        check(!a.unit.HasProcessedTurn() && a.move.CanMove() && tactical.usedUnits().empty() &&
              f.gameplay.calls == 601 && !f.d.unit.health.damage, "poor odds and doubled lethal self damage");
    } else {
        list.begin()->Location = {to.x + 5, to.y};
    }
    control.update.emplace_back([&](int priority) {
        if (priority == 1)
            check(a.unit.HasProcessedTurn() && tactical.remainingUnits().empty() &&
                  a.unit.GetAiController() == control.controllers.at(0).GetID(), "attack precedes controller release");
        return true;
    });
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(control.IsDoneTurn() && !a.move.CanMove() && !a.move.attacks_remaining && a.unit.HasProcessedTurn() &&
          a.unit.GetAiController() == UINT32_MAX && control.findUnit(archer)->controller == UINT32_MAX &&
          tactical.remainingUnits().empty() && a.unit.GetLocation() == from, "orders consume movement and release control");
    check(f.d.unit.health.damage == (hasAttack ? 29 : 0) && f.gameplay.calls == (hasAttack ? 602 : 601) &&
          f.gameplay.seed == (hasAttack ? 0x0b018ff3u : 0xb3d48262u), "only an accepted tactical shot consumes RNG");
    f.grants.barbarians = nullptr;
    tactical.Uninitialize();
    a.unit.SetAiPlanner(nullptr);
    game.commands = nullptr;
    owner.external_targets = nullptr;
}

void tactical_priorities() {
    using GameCore::Context::Globals;
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "tactical database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    GameCore::Game::Instance game;
    struct Restore {
        GameCore::Context::Instance* context = Globals::GetContext();
        GameCore::Game::Instance* game = Globals::GetGame();
        ~Restore() {
            Globals::ms_pkCurrentGame = game;
            Globals::ms_pkCurrentContext = context;
        }
    } restore;
    Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    definitions.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    Test::loadTacticalRules(raw);
    auto district = std::make_unique<GameCore::Definition::District>();
    district->SetDistrictType("DISTRICT_ENCAMPMENT");
    district->SetHitPoints(100);
    const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions())
        .push_back(std::move(district));
    auto global = std::make_unique<GameCore::AI::GlobalAi>();
    game.global_ai = global.get();
    Globals::ms_pkCurrentGame = &game;
    global->Initialize();
    tactical_unit_attack(0, Religion::minor_level, "TARGET_HIGH_PRIORITY_UNIT", true);
    tactical_unit_attack(1, Initialization::barbarian, "TARGET_MEDIUM_PRIORITY_UNIT", true);
    tactical_unit_attack(1, Initialization::barbarian, "TARGET_MEDIUM_PRIORITY_UNIT", true, true);
    tactical_unit_attack(1, Initialization::barbarian, "TARGET_MEDIUM_PRIORITY_UNIT", false, true);
    tactical_unit_attack(2, Initialization::free_cities, "TARGET_LOW_PRIORITY_UNIT", true);
    tactical_unit_attack(0, Religion::minor_level, "TARGET_HIGH_PRIORITY_UNIT", false);
    global->Uninitialize();
}

void camp_defense() {
    namespace AI = GameCore::AI;
    Fixture f;
    f.game.operations = &f.registry;
    f.game.grants = &f.grants;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Initialization::barbarian;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.game = &f.game;
    f.game.players[barbarian].id = barbarian;
    GameCore::Definition::TargetTypeCollection types;
    for (auto name : {"TARGET_CIVILIAN_UNIT", "TARGET_TRADER", "TARGET_RELIGIOUS_CIVILIAN",
                      "TARGET_LOW_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    AI::Targets targets;
    targets.targetTypes = &types;
    owner.external_targets = &targets;
    AI::AiTarget enemy;
    enemy.TargetType = AI::AiTargetType{4};
    enemy.TargetId = UnitLifetime::GetComponentID(f.d.unit);
    enemy.Location = to;
    const_cast<AI::TargetList&>(targets.GetTargetList()).push_back(enemy);
    auto& a = f.a;
    a.context.player_human = a.context.unit_human = false;
    a.move.attacks_remaining = 1;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 0, f.grid);
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.grid.GetPlotXY(i);
    AI::Planning::Instance planner;
    planner.bindPlacement(a.unit, f.grants, f.placement, plots);
    planner.Initialize(&a.unit, targets, 0);
    planner.Execute();
    planner.AddReachablePosition(from, from, 1, FixedPointT<8>{2}, true);
    planner.DoCombatSimulations();
    const auto* preview = planner.TargetInfo(enemy.TargetId, enemy.TargetType);
    check(preview && preview->NumAttackPositions == 1 && preview->ExpectedDamage[0] > 0 &&
          preview->ExpectedReturnDamage[0] < a.unit.health.max_damage && f.gameplay.calls == 601,
          "a survivable camp shot is available without gameplay draws");
    a.unit.SetAiPlanner(&planner);
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& unit) -> auto& {
        check(&unit == &a.unit, "camp defense actor");
        return a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    f.game.commands = &commands;
    AI::Tactical tactical;
    tactical.bindTurn(owner, {archer});
    AI::TacticalCampTest::defend(tactical, archer, from);
    check(!a.move.attacks_remaining && a.unit.GetLocation() == from && tactical.usedUnits().empty() &&
          !a.unit.HasProcessedTurn() && f.d.unit.health.damage == 29 && f.gameplay.calls == 602 &&
          f.gameplay.seed == 0x0b018ff3u, "stationary camp defense fires once without finishing the tactical turn");
    a.unit.SetAiPlanner(nullptr);
    f.game.commands = nullptr;
    owner.external_targets = nullptr;
}

void camp_ranged(bool canFire) {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    Fixture f;
    f.game.operations = &f.registry;
    f.game.grants = &f.grants;
    f.config.slots[0].status = 1;
    f.config.slots[0].level = Religion::minor_level;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.game = &f.game;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    AI::Military military;
    AI::Control::Manager control;
    owner.military_ai = &military;
    owner.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&owner);
    owner.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& op = military.install(0x10003, owner);
    tree.AssignOperation(&op);
    auto& team = op.editTeams().emplace_back();
    team.SetTargetPoint(to);
    team.m_teamMembers = {archer};
    auto& a = f.a;
    a.context.player_human = a.context.unit_human = false;
    a.move.attacks_remaining = canFire ? 1 : 0;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 0, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 0, f.grid);
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& unit) -> auto& {
        check(&unit == &a.unit, "camp attack actor");
        return a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    f.game.commands = &commands;
    BT::OperationAttackTarget::Execute(tree.editDefinitions()[0].Data, tree, manager, owner);
    check(std::ranges::count(f.events, ops::Event{ops::EventType::inserted, 0, f.request.runtime_id}) == 1,
          "occupied camp submits one ranged order even with no attacks left");
    check(a.unit.HasProcessedTurn() && !a.move.CanMove() && a.unit.GetLocation() == from &&
          !a.move.attacks_remaining && a.unit.operations.queue.empty(), "shot attempts always finish moves");
    check(f.d.unit.health.damage == (canFire ? 29 : 0) && f.gameplay.calls == (canFire ? 602u : 601u) &&
          f.gameplay.seed == (canFire ? 0x0b018ff3u : 0xb3d48262u),
          "only the legal ranged attack damages the guard and consumes a gameplay draw");
    f.game.commands = nullptr;
}

void operation_siege() {
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    Fixture f;
    auto& game = f.game;
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    game.players[barbarian].id = barbarian;
    game.grants = &f.grants;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    AI::Military military;
    AI::Control::Manager control;
    AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_ENEMY_COMBAT_DISTRICT");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    targets.targetTypes = &types;
    owner.external_targets = &targets;
    owner.military_ai = &military;
    owner.ai_control = &control;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    BT::Manager manager;
    manager.Initialize(&owner);
    owner.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_SIEGE_CITY, {}};
    const auto update = [&] { return BT::OperationSiegeCityNode::Update(node.Data, owner, tree); };
    const auto execute = [&] { BT::OperationSiegeCityNode::Execute(node.Data, tree, manager, owner); };
    auto& config = f.config.slots[0];
    config.level = Religion::minor_level;
    config.status = 1;
    check(update() == BT_FAILURE, "missing siege operation");
    auto& op = military.install(0x10003, owner);
    tree.AssignOperation(&op);
    op.editTarget().TargetType = AI::AiTargetType{0};
    op.editTarget().Location = to;
    op.editTarget().Enemy = GameCore::PlayerTypes{-1};
    check(update() == BT_SUCCESS, "finished siege precedes enemy and control checks");
    targets.EditKnowledgeBase().m_knownCities.emplace_back().m_location = to;
    check(update() == BT_ERROR, "active siege without enemy");
    op.editTarget().Enemy = GameCore::PlayerTypes{barbarian};
    check(update() == BT_FAILURE, "siege requires tree control");
    NpcUnit controlled{.controller = tree.GetControlId(), .record = &f.a.unit};
    control.units.push_back(&controlled);
    f.a.unit.operations.delayed_death = true;
    check(update() == BT_FAILURE, "dying siege unit ignored");
    f.a.unit.operations.delayed_death = false;
    check(tree.UpdateNode(0, owner, node, tree.editDecisions()[0]) == BT_SUCCESS, "siege leaf dispatch");

    const PlotCoord east{to.x + 2, to.y}, eastApproach{to.x + 1, to.y};
    Participant support{f.grants.State(0), 0, 0x10003, east, f.promotions, f};
    NpcUnit companion{.controller = tree.GetControlId(), .record = &support.unit};
    control.units.push_back(&companion);
    const auto originalActor = f.combat_world.actor;
    f.combat_world.actor = [&](const auto& moving) -> Actor& {
        return &moving == &support.move ? support.actor : originalActor(moving);
    };
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& unit) -> auto& {
        if (&unit == &support.unit) return support.manager;
        check(&unit == &f.a.unit, "siege orders use controlled unit");
        return f.a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;
    Orders rows{{{ops::move_to_hash}, {GameCore::Unit::Operations::RangeAttack::GetOperationHash()}}};
    Registry registry{rows};
    registry.Initialize();
    registry.RegisterAvailable({.ranged = &f.combat_world});
    registry.Bind(f.a.context);
    game.operations = &registry;
    auto& a = f.a;
    a.context.player_human = a.context.unit_human = false;
    const PlotCoord origin{to.x - 2, to.y}, approach{to.x - 1, to.y};
    a.unit.operations.location = a.group.location = origin;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, origin, 0, f.grid);
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) {
        plots[i].location = f.grid.GetPlotXY(i);
        plots[i].terrain_cost = 1;
    }
    const auto index = f.grid.GetPlotIndex(to);
    plots[index].district = f.site;
    plots[index].owner = barbarian;
    f.placement.players[barbarian].blocked_entry = {false};
    a.group.formation.domain = a.move.domain;
    GameCore::Formation::Movement pool{{false, true}};
    pool.Initialize(f.grid);
    AI::Planning::Instance planner;
    planner.bindPlacement(a.unit, f.grants, f.placement, plots);
    planner.bindSearch(pool, f.vision.GetVisibility(0), {1, 2, 1, 2});
    planner.Initialize(&a.unit, targets, 2);
    planner.Execute();
    a.unit.SetAiPlanner(&planner);
    registry.Bind(support.context);
    support.context.map = &f.grid;
    support.context.unit_human = support.context.player_human = false;
    support.group.formation.domain = support.move.domain;
    support.actor.enable_wall_attack = true;
    support.move.bombard_combat = 20;
    support.unit.operations.timer = 1;
    f.grants.occupants.AddUnit(UnitLifetime::GetComponentID(support.unit), east, 0);
    GameCore::Rules::Players::Shared::Instance eastRules{f.grid, support.group.formation, support.player.units, 0, 0};
    eastRules.players = f.placement.players;
    eastRules.relations = f.placement.relations;
    eastRules.definitions = f.placement.definitions;
    AI::Planning::Instance eastPlanner;
    eastPlanner.bindPlacement(support.unit, f.grants, eastRules, plots);
    eastPlanner.bindSearch(pool, f.vision.GetVisibility(0), {1, 2, 1, 2});
    eastPlanner.Initialize(&support.unit, targets, 2);
    eastPlanner.Execute();
    support.unit.SetAiPlanner(&eastPlanner);
    f.cities.plots.resize(f.grid.GetPlotCount());
    auto& city = f.cities.players[barbarian].cities.try_emplace(
        7, WorkerCityID{barbarian, 7}, f.grants.State(barbarian).religion).first->second;
    city.identity.location = to;
    lifetime.districts.emplace(index, UnitLifetime::District{city.key, f.damage});
    lifetime.best_defender = [&](Id id, PlotCoord p) { return f.placement.GetBestDefender(p, -1, id, nullptr, 1); };
    lifetime.enemy_or_zoc = [&](Id id, PlotCoord p) {
        return GameCore::Combat::Manager::IsEnemyOrZOC(id, p, f.placement);
    };

    auto& queue = a.unit.operations.queue;
    a.unit.operations.timer = 1;
    config.level = Initialization::major;
    check(update() == BT_FAILURE, "major siege remains external");
    execute();
    config.level = Initialization::barbarian;
    config.status = 3;
    execute();
    config.status = 1;
    a.move.bombard_combat = 30;
    a.actor.bypass_walls = true;
    GameEffects::ObjectPool effectPool;
    GameEffects::Instance effects{effectPool};
    const GameEffects::EffectParameters params{effects, {}, {}};
    GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses castle;
    GameEffects::Effects::AdjustCityPreventBypassOuterDefenses fort;
    check(castle.Initialize(params) && castle.Apply(&city), "Castle prevents wall attacks");
    execute();
    check(queue.empty() && !a.unit.HasProcessedTurn(), "protected walls and bombard exclusion");
    check(castle.Remove(&city) && fort.Initialize(params) && fort.Apply(&city), "Star Fort prevents bypass");
    execute();
    check(queue.empty() && support.unit.operations.queue.empty() && !a.unit.HasProcessedTurn() &&
          !support.unit.HasProcessedTurn(), "bypass protection also blocks both wall approaches");
    const CityWalls defenses{city};
    f.district.walls = &defenses;
    lifetime.districts.erase(index);
    GameCore::FreeCities::Manager free;
    auto& record = free.cities.emplace_back();
    record.alive = true;
    record.urban_defenses = 200;
    record.location = city.identity.location = approach;
    f.combat_world.free_cities = &free;
    const auto previousLevel = f.config.slots[barbarian].level;
    f.config.slots[barbarian].level = Initialization::free_cities;
    check(game.IsFreeCities(barbarian), "siege enemy uses Free Cities defenses");
    execute();
    check(queue.empty() && !a.unit.HasProcessedTurn() && support.unit.operations.queue.empty() &&
          !support.unit.HasProcessedTurn(), "free city defenses block both approaches at the owning city");
    record.alive = false;
    execute();
    f.config.slots[barbarian].level = previousLevel;
    f.combat_world.free_cities = nullptr;
    f.district.walls = nullptr;
    lifetime.districts.emplace(index, UnitLifetime::District{city.key, f.damage});
    city.identity.location = to;
    check(fort.Remove(&city), "remove Star Fort bypass protection");
    check(a.unit.HasProcessedTurn() && queue.size() == 1 && !queue.front().flags &&
          queue.front().parameters->target == approach, "wall bypass moves first without coverage flags");
    const auto& secondQueue = support.unit.operations.queue;
    check(support.unit.HasProcessedTurn() && secondQueue.size() == 1 && !secondQueue.front().flags &&
          secondQueue.front().parameters->target == eastApproach && f.gameplay.calls == 601,
          "second wall attacker uses its own formation search on the opposite side");
    support.manager.Clear();
    support.unit.SetAiPlanner(nullptr);
    control.units.pop_back();
    a.manager.Clear();
    roster.manager.SetProcessedTurn(archer, false);
    a.unit.operations.timer = 1;
    a.actor.bypass_walls = false;
    a.move.bombard_combat = 0;
    a.unit.zoc = true;
    planner.Reinitialize(targets, 2);
    const auto isolated = f.grid.GetAdjacentPlot(to, 0)->location;
    const auto connected = f.grid.GetAdjacentPlot(to, 3)->location;
    plots[f.grid.GetPlotIndex(isolated)].river_crossings = (1 << 2) | (1 << 4);
    planner.AddReachablePosition(isolated, origin, 1, FixedPointT<8>{1}, false);
    planner.AddReachablePosition(connected, origin, 1, FixedPointT<8>{1}, false);
    // Keep the lifetime siege query off this tile while checking the assignment's occupant filter.
    f.cities.plots.at(f.grid.GetPlotIndex(connected)).impassable = true;
    auto& occupants = f.grants.occupants;
    const auto key = UnitLifetime::GetComponentID(a.unit);
    occupants.AddUnit(key, connected, 0);
    execute();
    check(queue.empty() && !a.unit.HasProcessedTurn(), "assigned unit blocks its own occupied ring position");
    occupants.RemoveUnit(key, connected, 0);
    occupants.AddUnit({PlayerTypes(0), archer, ComponentID::CITY}, connected, 0);
    execute();
    occupants.RemoveUnit({PlayerTypes(0), archer, ComponentID::CITY}, connected, 0);
    check(a.unit.HasProcessedTurn() && queue.size() == 1 && queue.front().flags == 0x10 &&
          queue.front().parameters->target == connected && f.gameplay.calls == 601,
          "three covered directions beat an earlier isolated river plot without combat RNG");
    a.manager.Clear();
    a.unit.operations.timer = 0;
    roster.manager.SetProcessedTurn(archer, false);
    // The archer remains two tiles away. All adjacent plots now block passage.
    for (int d = 0; d < 6; ++d)
        f.cities.plots.at(f.grid.GetAdjacentPlot(to, d)->index).impassable = true;
    a.move.attacks_remaining = 0;
    execute();
    check(!a.unit.HasProcessedTurn() && queue.empty() && !f.hp && !f.wall && f.gameplay.calls == 601,
          "ranged admission failure leaves siege unit unprocessed");
    a.move.attacks_remaining = 1;
    config.level = Religion::minor_level;
    tree.editActions()[0] = update();
    tree.DoGameCoreActions(tree.GetRequestPriority());
    check(a.unit.HasProcessedTurn() && !a.move.attacks_remaining && f.hp > 0 && f.wall > 0 &&
          f.gameplay.calls == 603 && f.gameplay.seed == 0x327884b0,
          "city-state siege dispatch resolves a legal ranged attack with two draws");
    a.unit.SetAiPlanner(nullptr);
    game.commands = nullptr;
    owner.external_targets = nullptr;
}

void operation_district(bool stockTree, bool naval = false) {
    Fixture f;
    auto& game = f.game;
    game.players[barbarian].id = barbarian;
    game.operations = &f.registry;
    game.grants = &f.grants;
    auto& owner = game.players[0];
    owner.id = 0;
    owner.game = &game;
    f.config.slots[0].level = Simulation::Religion::minor_level;
    Simulation::CityTransfer::World transfers{f.cities};
    Simulation::CityTransfer::Player acting{transfers, 0};
    Simulation::CityTransfer::Roster roster{acting};
    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_ENEMY_COMBAT_DISTRICT");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    GameCore::AI::Targets targets;
    targets.targetTypes = &types;
    owner.external_targets = &targets;
    Simulation::DistrictConstruction::World sites{f.world, {}};
    Simulation::CityRangeAttack::DistrictStrength strength{f.grants, f.placement};
    f.vision.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.grid.GetPlotIndex(to), 0);
    f.vision.EditVisibility(0).SetGroupRevealed(Visibility::combined, f.grid.GetPlotIndex(to), false);
    targets.UpdateKnowledgeBase({}, owner, sites, strength);

    const auto location = f.p->location;
    f.empty.district = f.site;
    f.district.location = location;
    f.plot.owner = barbarian;
    auto& city = f.cities.players[barbarian].cities.try_emplace(
        7, WorkerCityID{barbarian, 7}, f.grants.State(barbarian).religion).first->second;
    city.identity.location = location;
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork work{state, f.p->index};
    work.location = location;
    work.id = f.damage.id;
    work.SetCity(city);
    GameCore::Player::Districts districts{};
    districts.districts.emplace(work.id, &work);
    sites.players[barbarian] = &districts;
    GameCore::Game::GlobalParameters rules;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.parameters = &rules;
    auto& observed = knowledge.m_knownCities.emplace_back();
    observed.m_id = GameCore::Player::CityID{GameCore::PlayerTypes{barbarian}, city.GetID()};
    auto& defense = observed.m_cityDefenses.emplace_back();
    defense.GarrisonDefense = 20;
    defense.OuterDefense = 10;
    GameCore::AI::Operation::Operation op;
    op.m_player = &owner;
    op.editTarget().TargetType = GameCore::AI::AiTargetType{0};
    op.editTarget().TargetId = work.GetComponentID(f.yields);
    op.editTeams().emplace_back().m_teamMembers = {archer};
    check(!op.IsTargetValid(false), "one ranged hit falls short of garrison healing");
    // Team traversal counts every occurrence. The fixture deals nine wall
    // damage per ranged preview against a healing threshold of twenty.
    op.editTeams().emplace_back().m_teamMembers = {archer, archer, archer};
    check(!op.IsTargetValid(false), "four weak hits do not exceed twice healing");
    op.editTeams().back().m_teamMembers.push_back(archer);
    check(op.IsTargetValid(false), "five weak hits accumulate across teams");
    op.editTeams().erase(op.editTeams().end() - 1);
    f.a.move.ranged_combat = 30;
    check(!op.IsTargetValid(false), "a single half-healing hit falls short");
    op.editTeams().emplace_back().m_teamMembers = {archer};
    check(op.IsTargetValid(false), "the second half-healing hit qualifies across teams");
    op.editTeams().erase(op.editTeams().end() - 1);
    f.a.move.ranged_combat = 25;
    f.a.actor.bypass_walls = true;
    check(op.IsTargetValid(false), "bypass against ordinary walls");
    PlayerBuildingProduction buildings;
    buildings.urban_defenses = 400;
    f.combat_world.wall_effects[barbarian].buildings = &buildings;
    check(!op.IsTargetValid(false), "urban defenses disable the immediate bypass");
    f.a.actor.bypass_walls = false;
    f.a.move.bombard_combat = 30;
    check(op.IsTargetValid(false), "bombard damage exceeds healing");
    check(f.gameplay.calls == 601 && !f.wall && !f.hp, "average damage previews do not resolve attacks");
    namespace AI = GameCore::AI;
    namespace BT = AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    AI::Military military;
    AI::Control::Manager control;
    AI::Tactical tactical;
    owner.military_ai = &military;
    owner.ai_control = &control;
    owner.m_pkTacticalAI = &tactical;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    BT::Manager manager;
    manager.Initialize(&owner);
    owner.behavior_trees = &manager;
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_OPERATION_CITY_ATTACK, {}};
    auto& assault = military.install(0x10003, owner);
    tree.AssignOperation(&assault);
    auto& members = assault.editTeams().emplace_back().m_teamMembers;
    // A saved team can refer to an earlier generation of the same roster slot.
    members = {UINT32_MAX, archer ^ 0x10000u};
    assault.editTarget() = op.target();
    assault.editTarget().Location = location;
    auto& config = f.config.slots[0];
    config.status = 1;
    const auto update = [&] { return BT::OperationAttackCityNode::Update(node.Data, owner, tree); };
    const auto execute = [&] { BT::OperationAttackCityNode::Execute(node.Data, tree, manager, owner); };
    check(update() == BT_SUCCESS, "completed operation bypasses terrain and control checks");
    observed.m_location = location;
    check(update() == BT_FAILURE, "missing city or district");
    f.plot.district = &state;
    check(update() == BT_FAILURE, "team membership does not imply tree control");
    NpcUnit controlled{.controller = tree.GetControlId(), .record = &f.a.unit};
    control.units.push_back(&controlled);
    f.a.unit.operations.delayed_death = true;
    check(update() == BT_FAILURE, "delayed death excluded from controlled units");
    f.a.unit.operations.delayed_death = false;
    check(tree.UpdateNode(0, owner, node, tree.editDecisions()[0]) == BT_RUNNING, "city attack dispatch");
    auto& definitions = const_cast<GameCore::Definition::DistrictCollection&>(
        GameCore::Definitions::GetDistrictDefinitions());
    check(!definitions.size(), "empty district catalog before loading attack rules");
    auto center = std::make_unique<GameCore::Definition::District>();
    center->SetDistrictType("DISTRICT_CITY_CENTER");
    definitions.push_back(std::move(center));
    auto camp = std::make_unique<GameCore::Definition::District>();
    camp->SetDistrictType("DISTRICT_ENCAMPMENT");
    camp->SetCollectionIndex(1);
    auto& encampment = *camp;
    definitions.push_back(std::move(camp));
    const PlotCoord campLocation{location.x + 3, location.y};
    PlotYield::DistrictState campState{1, true};
    auto& campPlot = f.yields.plots.at(f.map.GetPlotIndex(campLocation));
    campPlot.owner = barbarian;
    campPlot.district = &campState;
    assault.editTarget().Location = observed.m_location = campLocation;
    encampment.SetIsZOC(std::nullopt);
    check(update() == BT_FAILURE, "non-city district missing ZOC data");
    encampment.SetIsZOC(false);
    check(update() == BT_RUNNING, "ZOC is present even when false");
    encampment.SetIsZOC(true);
    check(update() == BT_RUNNING, "non-city combat district with ZOC");
    assault.editTarget().Location = observed.m_location = location;
    GameCore::District::Combat fort;
    fort.hit_points = 200;
    work.defenses = &fort;
    work.combat = &f.damage;
    const PlotCoord origin{location.x - 1, location.y};
    f.a.unit.operations.location = f.a.group.location = origin;
    f.a.unit.vision.plots.emplace_back(f.grid.GetPlotIndex(location), 1);
    f.vision.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.grid.GetPlotIndex(location), 1);
    f.a.context.player_human = f.a.context.unit_human = false;
    f.a.move.attacks_remaining = 1;
    f.a.move.bombard_combat = 0;
    f.combat_world.joint_war_xp = {};
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, origin, 0, f.grid);
    std::vector<Movement::Plot> plots(f.grid.GetPlotCount());
    for (unsigned i = 0; i < plots.size(); ++i) plots[i].location = f.grid.GetPlotXY(i);
    if (naval) {
        f.a.group.formation.domain = f.a.move.domain = 0;
        f.yields.plots.at(f.map.GetPlotIndex(origin)).terrain = 1;
        plots[f.grid.GetPlotIndex(origin)].water = true;
        f.target.water = true;
        f.placement.plot = [&](PlotCoord p) -> const Movement::Plot& {
            return p == location ? f.empty : f.target;
        };
    }
    plots[f.grid.GetPlotIndex(location)].district = f.site;
    GameCore::Game::DiplomaticRelations diplomacy(64);
    AI::Planning::Instance planner;
    planner.bindPlacement(f.a.unit, f.grants, f.placement, plots);
    planner.bindCombat(diplomacy, sites);
    AI::AiTarget candidate;
    candidate.TargetId = assault.target().TargetId;
    candidate.TargetType = assault.target().TargetType;
    candidate.Location = location;
    auto& list = const_cast<AI::TargetList&>(targets.GetTargetList());
    list.clear();
    list.push_back(candidate);
    planner.Initialize(&f.a.unit, targets, 0);
    planner.Execute();
    planner.AddReachablePosition(origin, origin, 1, FixedPointT<8>{2}, true);
    planner.DoCombatSimulations();
    const auto* preview = planner.TargetInfo(candidate.TargetId, AI::AiTargetType{-1});
    check(preview && preview->NumAttackPositions == 1 && preview->ExpectedDamage[0] == (naval ? 18 : 9) &&
          !planner.TargetInfo(candidate.TargetId, AI::AiTargetType{1}) && f.gameplay.calls == 601,
          "planner selects the larger wall preview without gameplay draws");
    if (!stockTree && !naval) {
        const PlotCoord other{location.x + 1, location.y};
        planner.AddReachablePosition(other, origin, 2, FixedPointT<8>{1}, true);
        city.turn.combat.ChangeHitPointsModifier(100);
        sites.city_defenses = [](const auto&) { return CityDefenses{.max_ranged_strength_trained = 30}; };
        auto previous = f.combat_world.effect;
        std::vector<PlotCoord> replies;
        f.combat_world.effect = [&](Stage stage, const GameCore::Combat::Results& result) {
            if (stage != Stage::forget || !result.GetDistrict(Slot::attacker)) return;
            check(result.GetUnit(Slot::attacker) == &f.a.actor && result.GetUnit(Slot::defender) == &f.a.actor &&
                  result.GetDistrict(Slot::defender) == &f.district && result.GetVersusType() == 0xc2f3d823 &&
                  result.defense.strength.base_q8 == f.site.base_defense_q8,
                  "reply keeps both member arrays and uses district defense");
            replies.push_back(result.GetLocation());
        };
        for (int bombard : {30, 0}) {
            f.a.move.bombard_combat = bombard;
            replies.clear();
            planner.DoCombatSimulations();
            check(preview->NumAttackPositions == 2 && replies == std::vector<PlotCoord>{origin, other} &&
                  preview->ExpectedReturnDamage[0] == preview->ExpectedReturnDamage[1] &&
                  !preview->ExpectedTargetReturnDamage[0] && !preview->ExpectedTargetReturnDamage[1] &&
                  !f.hp && !f.wall && f.gameplay.calls == 601 && f.gameplay.seed == 0xb3d48262,
                  "one district reply per attack position without resolution or RNG");
        }
        f.combat_world.effect = std::move(previous);
        city.turn.combat.ChangeHitPointsModifier(-100);
        sites.city_defenses = {};
        planner.DoCombatSimulations();
        check(!preview->ExpectedReturnDamage[0] && !preview->ExpectedReturnDamage[1],
              "unarmed district leaves both return slots clear");
    }
    f.a.unit.SetAiPlanner(&planner);
    if (!stockTree && !naval) {
        auto* previous = std::exchange(game.GetSignals().build, &f.builder);
        auto& defender = f.yields.players.slots[barbarian];
        const auto previousViewer = defender;
        defender = {barbarian, &f.viewer};
        GameCore::City::Districts zoning{districts, f.yields, {&work}};
        city.queue.effects.districts = &zoning;
        auto previousCity = std::exchange(f.plot.city_id, city.GetID());
        const auto alpha = [&] {
            return BT::CanAlphaStrikeCityNode::Update(node.Data, BT_READY, false, owner, tree);
        };
        const int best = std::max(preview->ExpectedDamage[0], preview->ExpectedDamage[1]);
        fort.damage = 200 - 2 * best - 1;
        check(alpha() == BT_FAILURE, "only the best predicted hit per member counts against odd remaining health");
        ++fort.damage;
        check(alpha() == BT_SUCCESS, "recycled member reaches exactly half remaining garrison health");
        f.a.unit.operations.delayed_death = true;
        check(alpha() == BT_FAILURE, "pending death removes the member from the damage sum");
        f.a.unit.operations.delayed_death = false;
        fort.damage = 200 - 4 * best;
        members.push_back(archer);
        check(alpha() == BT_SUCCESS && f.gameplay.calls == 601 && f.gameplay.seed == 0xb3d48262,
              "duplicate member slots count twice without resolving combat or advancing RNG");
        members.pop_back();
        fort.damage = 0;
        f.plot.city_id = previousCity;
        city.queue.effects.districts = nullptr;
        defender = previousViewer;
        game.GetSignals().build = previous;
    }
    GameCore::Unit::Manager lifetime{f.cities};
    FormationCommands::State formations{lifetime, {}, [&](GameCore::Unit::Instance& u) -> auto& {
        check(&u == &f.a.unit, "attack actor");
        return f.a.manager;
    }, {}};
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.formation = &formations;
    game.commands = &commands;
    owner.GetTacticalAI().bindTurn(owner, {archer});
    config.level = Initialization::major;
    check(update() == BT_FAILURE, "major city operations remain external");
    execute();
    config.level = Initialization::barbarian;
    config.status = 3;
    check(update() == BT_RUNNING, "human guard applies at execution");
    execute();
    config.status = 1;
    list.begin()->Location.x += 4;
    execute();
    list.begin()->Location = location;
    list.begin()->TargetType = AI::AiTargetType{-1};
    execute();
    check(f.a.move.CanMove() && !f.a.unit.HasProcessedTurn() && tactical.usedUnits().empty() &&
          f.gameplay.calls == 601 && !f.hp && !f.wall, "rejected city orders leave combat untouched");
    config.level = Religion::minor_level;
    list.begin()->TargetType = candidate.TargetType;
    f.a.unit.operations.delayed_death = true;
    execute();
    f.a.unit.operations.delayed_death = false;
    check(tactical.usedUnits().empty() && f.gameplay.calls == 601, "dying attacker skipped at execution");
    auto teardown = game.GetSignals().combat_occurred.Subscribe(
        [&](const GameCore::Combat::Results&) { assault.Uninitialize(); });
    if (naval) {
        auto* raid = manager.CreateBehaviorTree("Naval Superiority Tree", "Naval Superiority", nullptr, nullptr);
        check(raid && raid->nodeCount() == 15, "stock tree for coastal bombardment");
        raid->AddToAiControl(owner, AI::Control::ControlPriority{2});
        controlled.controller = raid->GetControlId();
        f.a.unit.SetAiController(controlled.controller);
        auto& pillage = raid->editDefinitions()[13];
        raid->editActions()[13] = raid->UpdateNode(13, owner, pillage, raid->editDecisions()[13]);
        raid->DoGameCoreActions(raid->GetRequestPriority());
        check(raid->actions()[13] == BT_RUNNING && f.hp > 0 && f.wall > 0 &&
              !f.a.move.CanMove() && !f.a.move.attacks_remaining && f.a.unit.HasProcessedTurn() &&
              tactical.usedUnits() == GameCore::IdList{archer, archer} && f.gameplay.calls == 603,
              "naval pillage attacks a coastal combat district and spends two combat draws");
        manager.DestroyTree(raid->GetTreeId(), UINT32_MAX);
    } else if (stockTree) {
        // Run the full attack from the root with one archer already assigned
        // and a known enemy city. A combat callback ends the operation while
        // the city attack node is still executing.
        tree.Uninitialize();
        config.level = Initialization::barbarian;
        control.initialized = true;
        AI::InfluenceMap influence;
        owner.influence_map = &influence;
        AI::GrandStrategic strategic;
        owner.grand_strategic_ai = &strategic;
        f.grants.types.resize(1);
        f.grants.types[0].ranged = f.a.move.ranged_combat;
        const std::vector<NpcUnitDefinition> units{{"UNIT_ARCHER", {"CLASS_RANGED"}, 15}};
        NpcPlayer tribePlayer{0, f.yields, units};
        GameCore::Barbarian::Manager tribes;
        tribes.player = &tribePlayer;
        tribes.names = {{0}};
        tribes.tribes.emplace_back().name = 0;
        auto& type = tribes.types.emplace_back();
        type.melee = "CLASS_MELEE";
        type.ranged = "CLASS_RANGED";
        type.siege = "CLASS_SIEGE";
        type.support = "CLASS_SUPPORT";
        manager.grants = &f.grants;
        manager.barbarians = &tribes;
        auto* attack = manager.CreateOneUseBehaviorTree("Barbarian City Attack", "Operation");
        check(attack && attack->nodeCount() == 26, "loaded complete barbarian assault tree");
        const auto id = attack->GetTreeId();
        const AI::Control::ControlPriority priority{4};
        attack->AddToAiControl(owner, priority);
        attack->SetRecruitPriority(priority);
        attack->AssignOperation(&assault);
        AI::GameModifierAnalysis trigger;
        trigger.City = &city;
        attack->AssignTrigger(trigger);
        assault.editTreeManagerId() = id;
        assault.editTreeControlId() = attack->GetControlId();
        assault.editTarget().Enemy = GameCore::PlayerTypes{barbarian};
        auto& team = assault.editTeams().front();
        members.clear();
        team.Initialize(&owner, assault.editOpDefinition().Teams.emplace_back());
        assault.SetTargetAndRallyPoints(location, origin);
        controlled.SetBarbarianTribeIndex(0);
        check(assault.AssignToTeam(&f.a.unit, 0), "assign existing barbarian archer");
        team.UpdateUnits(attack->GetControlId(), {}, &game.players[barbarian], true, true);
        check(!assault.IsFinished() && assault.IsReady() && assault.IsActive() && team.size() == 1,
              "known city and ready team before stock dispatch");
        check(attack->Update(priority) && attack->GetActionState() == BT_RUNNING && attack->actionsTaken(),
              "assault remains running during city attack");
        const auto& result = attack->actions();
        check(result[8] == BT_SUCCESS && result[9] == BT_READY && result[13] == BT_SUCCESS &&
              result[17] == BT_SUCCESS && result[19] == BT_SUCCESS && result[20] == BT_RUNNING &&
              result[22] == BT_SUCCESS && result[23] == BT_SUCCESS && result[25] == BT_READY,
              "stock recruitment, rally, siege and attack precede owner notification");
        check(!f.a.move.CanMove() && f.a.unit.HasProcessedTurn() && !f.a.move.attacks_remaining &&
              tactical.usedUnits() == GameCore::IdList{archer, archer} && f.hp > 0 && f.wall > 0 &&
              f.gameplay.calls == 603, "stock assault damages city with two combat draws");
        check(assault.teams().empty() && !assault.IsActive() && attack->markedForDestroy() &&
              controlled.controller == attack->GetControlId(), "combat retires teams before tree cleanup");
        check(attack->CheckForDestroy(priority) && !manager.FindById(id) && !military.GetOperation(0x10003) &&
              control.controllers.empty() && controlled.controller == UINT32_MAX &&
              f.a.unit.GetAiController() == UINT32_MAX && f.gameplay.calls == 603,
              "tree cleanup removes operation and returns archer without another draw");
        owner.influence_map = nullptr;
        owner.grand_strategic_ai = nullptr;
        manager.barbarians = nullptr;
    } else {
        assault.editTeams().emplace_back().m_teamMembers = {archer};
        assault.editTarget().Location = observed.m_location = campLocation;
        tree.editActions()[0] = tree.UpdateNode(0, owner, node, tree.editDecisions()[0]);
        check(tree.actions()[0] == BT_RUNNING, "encampment dispatch before nearby district attack");
        tree.DoGameCoreActions(tree.GetRequestPriority());
        check(!f.a.move.CanMove() && f.a.unit.HasProcessedTurn() && !f.a.move.attacks_remaining &&
              tactical.usedUnits() == GameCore::IdList{archer, archer} && f.hp > 0 && f.wall > 0 &&
              f.gameplay.calls == 603, "ranged hit then final pass consume the turn with two combat draws");
        check(assault.teams().empty() && tree.actionsTaken(), "distance-three hit tears down teams during combat");
        config.level = Initialization::barbarian;
        assault.editTeams().emplace_back().m_teamMembers = {archer};
        execute();
        check(tactical.usedUnits().size() == 2 && f.gameplay.calls == 603, "exhausted team is skipped");
    }
    definitions.clear();
    f.a.unit.SetAiPlanner(nullptr);
    game.commands = nullptr;
    owner.m_pkTacticalAI = nullptr;
    owner.external_targets = nullptr;
}

void districts() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a;
    auto r = f.buildings();
    f.target.district = f.site;
    f.game.players[0].era = 2;
    f.game.players[barbarian].era = 3;
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 0, f.grid);
    check(w.GetDefenseType(f.district, a.actor) == outer, "walls first");
    a.actor.bypass_walls = true;
    check(w.GetDefenseType(f.district, a.actor) == garrison, "bypass selects garrison");
    a.actor.bypass_walls = false;
    w.GenerateRangedUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -17 * 256 && r.defense.damage_to == 1 && r.defense.outer == 9 &&
          r.attack.era == 2 && r.defense.era == 3 && r.defense_type == outer && r.attack.xp == 3, "ranged district penalty and wall scaling");
    check(w.CalculateDamage(r, garrison, nullptr) == 1 && w.CalculateDamage(r, outer, nullptr) == 9,
          "garrison and wall separately");
    a.actor.bypass_walls = true;
    check(w.CalculateDamage(r, garrison, nullptr) == 19, "adjacent bypass");
    PlayerBuildingProduction buildings;
    buildings.urban_defenses = 400;
    w.wall_effects[barbarian].buildings = &buildings;
    check(w.CalculateDamage(r, garrison, nullptr) == 1, "urban defense prevents bypass");
    a.actor.ignore_district_penalty = true;
    w.GenerateRangedUnitVsDistrictCombatResults(r, nullptr);
    check(r.defense.outer == 36 && r.attack.strength.modifier_q8 == 0, "ignore ranged penalty");
    a.actor.ignore_district_penalty = false;
    a.move.bombard_combat = 30;
    f.game.players[barbarian].era = 4;
    w.GenerateBombardUnitVsDistrictCombatResults(r, nullptr);
    check(r.type == Type::bombard && r.attack.strength.base_q8 == 30 * 256 &&
          r.attack.era == 2 && r.defense.era == 4 &&
          r.defense.damage_to == 1 && r.defense.outer == 44 && r.defense.final_outer == 44,
          "bombard full wall damage");
    w.ResolveRangedUnitVsDistrictCombat(r);
    check(f.wall == 44 && f.hp == 1 && f.damage.last_turn_damaged == 1 &&
          f.damage_types == std::vector<Hash>{outer, garrison} && a.xp.points == 3, "walls applied first");
    ChangeDamage(nullptr, 9, outer, 0, 5);
    ChangeDamage(&f.district, 200, outer, 0, 5);
    check(f.wall == 100 && f.damage.last_turn_damaged == 5 && w.GetDefenseType(f.district, a.actor) == garrison,
          "district manager clamp");
    f.hp = 200;
    w.GenerateBombardUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.xp == 0 && r.defense.strength.modifier_q8 == -10 * 256, "depleted garrison");
    f.hp = f.wall = 0;
    check(w.RangedAttackInto(a.actor, to) && f.hp == 1 && f.wall == 38 && f.gameplay.seed == 0x327884b0 &&
          f.gameplay.calls == 603 && !f.d.unit.health.damage && !a.move.attacks_remaining,
          "district priority, two draws and action consumption");
}

void update() {
    Fixture f;
    auto& a = f.a;
    auto& w = f.combat_world;
    ops::ProcessingData data;
    GameCore::Unit::Operations::Node node{f.request};
    a.move.attacks_remaining = 0;
    check(!f.handler.Update(a.manager, node, data) && !data.done && !data.action &&
          f.gameplay.calls == 601 && !f.d.unit.health.damage, "out of attacks at update");
    a.move.attacks_remaining = 1;
    f.defenders.clear();
    check(!w.RangedAttackInto(a.actor, 18, 13) && !w.RangedAttackInto(a.actor, nullptr) &&
          !w.RangedAttackInto(a.actor, f.grid.GetPlot(to)), "absent defender");
    check(a.manager.Execute(f.request) == ops::Result::rejected_removed &&
          a.unit.operations.queue.empty() && a.move.attacks_remaining == 1 && f.gameplay.calls == 601,
          "rejected queued order");
    f.defenders.push_back(&f.d.move);
    a.unit.range = 0;
    check(!f.handler.Update(a.manager, node, data) && data.done && !data.action &&
          f.d.unit.health.damage == 29, "update repeats target test only");
}

namespace commands = UnitCommands;

struct PriorityFixture : Fixture {
    GameCore::XP2::Unit::Commands::Manager commands;
    UnitCommands::Actor actor{a.manager, a.unit};
    GameCore::Unit::Commands::Request order;
    UnitCommands::Values args{{{UnitOperations::Key::x, to.x}, {UnitOperations::Key::y, to.y},
                                {0x97b20a17, 16}}};
    Id blocker_updates = 0;

    PriorityFixture() {
        commands.worlds.ranged = &combat_world;
        commands.Initialize();
        check(commands.MakeRequest(UnitCommands::priority_target, args, order), "priority location request");
        SetBypassCombatUnits(a.move, true);
        d.move.combat = d.unit.health.combat = 0;
        d.move.formation_class = 1;
    }

    GameCore::Unit::Commands::PriorityTarget& handler() {
        return dynamic_cast<GameCore::Unit::Commands::PriorityTarget&>(*commands.GetHandler(37));
    }
    void Send(Id owner, Hash unit, ops::Event event) override {
        if (event.type == UnitCommands::command_started)
            check(!a.move.remaining_q8 && owner == 0 && unit == archer &&
                  event.subtype == UnitCommands::priority_target, "finish unit before local command event");
        events.push_back(event);
    }
    void UpdateEndTurnBlockingState(Id owner) override {
        check(owner == 0 && !events.empty() && events.back().type == UnitCommands::command_started,
              "message updates blockers after command");
        ++blocker_updates;
    }
};

void priority_eligibility() {
    PriorityFixture f;
    auto& a = f.a;
    auto& h = f.handler();
    const auto allowed = [&](bool preview = false) { return h.CanStart(f.actor, f.order, preview, nullptr); };
    check(allowed() && allowed(true), "priority accepts support with modifier 16 and no combat escort");
    a.move.formation.reset();
    check(!allowed(true), "priority needs formation");
    a.move.formation = archer;
    a.move.remaining_q8 = 511;
    check(!allowed(true), "cannot fire after moving");
    a.actor.attack_after_moving = true;
    check(allowed(), "attack after moving");
    a.move.remaining_q8 = 0;
    check(!allowed(true), "even attack after moving requires positive movement");
    a.move.remaining_q8 = 1;
    SetBypassCombatUnits(a.move, false);
    check(!allowed(true), "requires bypass");
    SetBypassCombatUnits(a.move, true);
    a.move.embarked = true;
    check(!allowed(true), "embarked land gate");
    SetFightWhileEmbarked(a.move, true);
    check(allowed(), "embarked ability");
    a.move.embarked = false;
    a.move.domain = 1;
    check(allowed(), "priority permits air attackers");
    a.move.domain = 2;
    a.move.ranged_combat = 0;
    check(!allowed(true), "requires strength");
    a.move.bombard_combat = 30;
    check(allowed(), "bombard alone suffices");
    std::vector<const Unit*> stack{&a.move};
    f.placement.occupants = [&](PlotCoord loc, Id layer) -> Simulation::Movement::Occupants {
        check(layer == a.move.layer, "priority stack layer");
        if (loc == from) return stack;
        return f.defenders;
    };
    check(allowed(), "stack equal to limit");
    auto friend_unit = a.move;
    stack.push_back(&friend_unit);
    check(allowed(true) && !allowed(), "preview bypasses live stacking");
    stack.pop_back();
    a.unit.range = 0;
    check(!allowed(), "explicit target distance");
    a.unit.range = 2;
    a.unit.vision.plots.clear();
    check(!allowed(), "direct sight required at two");
    a.unit.range = 3;
    check(allowed(), "indirect priority at three");
    auto& visibility = f.vision.EditVisibility(0);
    visibility.SetGroupVisibilityCount(Visibility::combined, f.grid.GetPlotIndex(to), 0);
    visibility.SetGroupRevealed(Visibility::combined, f.grid.GetPlotIndex(to), true);
    check(!allowed() && allowed(true) && f.events.empty() && f.gameplay.calls == 601,
          "indirect still requires current visibility");
}

void priority_targets() {
    PriorityFixture f;
    auto& h = f.handler();
    auto& a = f.a;
    const auto query = GameCore::Unit::Commands::PriorityTarget::MakeRequest(f.commands);
    GameCore::Unit::Commands::PriorityTarget::Targets targets;
    const auto visit = [&](PlotCoord where, Id range) {
        h.VisitNeighbor(a.actor, from, range, *f.grid.GetPlot(where), targets);
    };
    visit(from, 2);
    visit(to, 2);
    const auto defense = f.grid.GetPlotIndex(to);
    check(targets.plots == std::vector<Id>{defense} && targets.types == std::vector<Id>{0x34fec04d} &&
          targets.any, "neighbor ignores unseen origin, marks legal support");
    auto& view = f.vision.EditVisibility(0);
    const auto origin = f.grid.GetPlotIndex(from);
    view.SetGroupVisibilityCount(Visibility::combined, origin, 1);
    visit(from, 2);
    check(targets.plots.size() == 1, "visible origin outside cached unit sight");
    visit(from, 3);
    check(targets.any && targets.types == std::vector<Id>{0x34fec04d, 0}, "retain previous legal flag");
    const PlotCoord distant{22, 12};
    view.SetGroupVisibilityCount(Visibility::combined, f.grid.GetPlotIndex(distant), 1);
    visit(distant, 3);
    check(targets.plots.size() == 2, "distance checked on indirect visitor");
    commands::Values out;
    constexpr Hash plots = 0x7341ab55, types = 0x257d8b5f;
    out.arrays[plots] = {7};
    a.unit.vision.plots.clear();
    check(!h.CanStart(f.actor, query, false, &out) && out.arrays.at(plots) == std::vector<Id>{7} &&
          !out.arrays.contains(types), "empty enumeration leaves results untouched");
    a.unit.range = 3;
    check(h.CanStart(f.actor, query, false, &out) &&
          out.arrays.at(plots) == std::vector<Id>{origin, defense} &&
          out.arrays.at(types) == std::vector<Id>{0, 0x34fec04d}, "center first, parallel target arrays");
    f.commands.hold_cycling[commands::priority_target] = true;
    check(f.commands.HoldCycling(f.actor) && !f.commands.GetResults(f.actor, query, false, &out),
          "cycling uses CanStart enumeration and inherited GetResults stays false");
    a.move.attacks_remaining = 0;
    check(!f.commands.HoldCycling(f.actor) && !h.CanStart(f.actor, query, false, &out) &&
          out.arrays.at(types) == std::vector<Id>{0, 0} && h.CanStart(f.actor, query, false, nullptr) &&
          !h.CanStart(f.actor, f.order, false, nullptr), "untargeted check without output skips attack test");
}

void priority_start() {
    PriorityFixture f;
    auto& a = f.a;
    auto& h = f.handler();
    check(h.CanStart(f.actor, f.order, false, nullptr), "eligible before defender leaves");
    f.defenders.clear();
    f.commands.Execute(f.actor, f.order);
    check(a.move.remaining_q8 == 512 && f.events.empty(), "manager rejects before Start");
    h.Start(f.actor, f.order);
    check(!a.move.remaining_q8 && a.move.attacks_remaining == 1 && f.events.size() == 1 &&
          f.events.back().type == commands::command_started && f.gameplay.calls == 601,
          "failed Start recheck still finishes movement and reports");

    PriorityFixture changed;
    Id selections = 0;
    changed.placement.occupants = [&](PlotCoord loc, Id) -> Simulation::Movement::Occupants {
        if (loc == to && ++selections == 1) return changed.defenders;
        return {};
    };
    changed.a.context.local_player = barbarian;
    changed.handler().Start(changed.actor, changed.order);
    check(selections == 2 && !changed.a.move.remaining_q8 && changed.a.move.attacks_remaining == 1 &&
          !changed.d.unit.health.damage && changed.events.empty() && changed.gameplay.calls == 601,
          "defender disappears between test and combat, nonlocal unit still finishes silently");

    PriorityFixture g;
    auto& sender = g.a;
    sender.move.attacks_remaining = 2;
    sender.move.move_after_attacking = 1;
    GameCore::Messages::UnitCommand message;
    GameCore::Cache::Unit::Manager cache{g.commands,
        [&](Id owner, Hash unit) { return owner == 0 && unit == archer ? &g.actor : nullptr; },
        [](Id) { return true; }, [](Id) { return true; },
        [&](const auto& sent) {
            std::stringstream body;
            commands::Codec wire{g.commands};
            wire.PutInBufferBody(body, sent);
            wire.SetFromBufferBody(body, message);
        }};
    cache.RequestCommand(0, archer, commands::priority_target, g.args);
    check(message.request.runtime_id == 37 && !g.d.unit.health.damage, "broadcast pending priority order");
    sender.context.turn_active = false;
    message.Execute(cache);
    check(!g.blocker_updates && sender.move.remaining_q8 == 512, "receiver rejects inactive turn");
    sender.context.turn_active = true;
    message.Execute(cache);
    check(g.blocker_updates == 1 && g.d.unit.health.damage == 65 && !sender.move.remaining_q8 &&
          sender.move.attacks_remaining == 1 && g.gameplay.calls == 601,
          "wire execution spends unit moves with another attack remaining");
    message.Execute(cache);
    check(g.blocker_updates == 1 && !g.kills, "duplicate rejected");
}

void priority_resolution() {
    Fixture f;
    auto& a = f.a;
    auto& d = f.d;
    auto& w = f.combat_world;
    SetBypassCombatUnits(a.move, true);
    a.unit.operations.fortify_turns = a.unit.health.fortify_turns = 2;
    a.unit.operations.needs_movement_completion = true;
    a.maintenance.SetHiddenVisibility(true);
    a.unit.operations.automation = d.unit.operations.automation = 4;
    a.move.move_after_attacking = 1;
    a.move.bombard_combat = a.move.ranged_combat;
    f.defenders.clear();
    check(!w.PriorityTargetAttackInto(a.actor, to) && a.unit.operations.fortify_turns == 2 &&
          a.unit.operations.automation == 4 && a.unit.operations.needs_movement_completion &&
          a.move.attacks_remaining == 1 && f.events.empty(), "no defender leaves attacker intact");
    auto escort = d.move;
    d.move.combat = d.unit.health.combat = 0;
    d.move.formation_class = 1;
    f.defenders = {&escort, &d.move};
    Type generated = Type::none;
    f.placement.delayed_death = [](const Unit&) { return false; };
    w.actor = [&](const Unit& unit) -> Actor& {
        check(&unit == &d.move, "priority selected the support");
        return d.actor;
    };
    w.effect = [&](Stage step, const GameCore::Combat::Results& r) {
        if (step == Stage::propose) {
            generated = r.type;
            check(a.unit.operations.automation == 4 && d.unit.operations.automation == 4,
                  "generate before clearing automation");
        }
    };
    check(w.PriorityTargetAttackInto(a.actor, to) && generated == Type::ranged &&
          d.unit.health.damage == 65 && !a.move.attacks_remaining && a.move.remaining_q8 == 512 &&
          !a.xp.points && !d.xp.points, "execution tie selects ranged, no forced finish in combat manager");
    check(!a.unit.operations.fortify_turns && !a.unit.health.fortify_turns &&
          a.unit.operations.automation == -1 && d.unit.operations.automation == -1 &&
          !a.unit.operations.needs_movement_completion && a.move.hidden_visibility &&
          !a.maintenance.hidden_visibility_forfeited, "priority preparation retains concealment");
    a.move.bombard_combat++;
    a.move.attacks_remaining = 1;
    w.effect = [&](Stage step, const GameCore::Combat::Results& r) {
        if (step == Stage::propose) generated = r.type;
    };
    check(w.PriorityTargetAttackInto(a.actor, to) && generated == Type::bombard &&
          d.unit.health.damage == 100 && f.kills == 1 && f.gameplay.calls == 601 &&
          f.gameplay.seed == 0xb3d48262, "bombard kills unarmed support without a damage draw");
}

void game_statistics() {
    Fixture f;
    GameCore::Game::Stats stats;
    auto result = f.units();
    f.a.unit.health.damage = 100;
    stats.OnCombatOccuredBeforeSignal(result);
    check(!stats.GetNumUnitsKilled(), "damage alone does not count a death");
    f.a.unit.operations.delayed_death = f.d.unit.operations.delayed_death = true;
    stats.OnCombatOccuredBeforeSignal(result);
    check(stats.GetNumUnitsKilled() == 1, "two delayed deaths increment once");
    result.attacker = nullptr;
    stats.OnCombatOccuredBeforeSignal(result);
    result.defender = nullptr;
    result.interceptor.actor = &f.d.actor;
    stats.OnCombatOccuredBeforeSignal(result);
    check(stats.GetNumUnitsKilled() == 2, "missing attacker and ignored support");
    stats.killed = INT32_MAX;
    stats.OnCombatOccuredBeforeSignal(f.buildings());
    check(stats.GetNumUnitsKilled() == INT32_MIN, "attacker alone and wrap");

    Fixture attack;
    Components::Context context;
    Components::Game owner(context, {});
    owner.AddComponent(std::make_unique<GameCore::Game::Stats>(), "GameStats");
    owner.stats_index = 0;
    attack.game.components = &owner;
    auto& live = *GameCore::Game::Stats::Get(owner);
    attack.combat_world.game_stats = &stats;
    attack.d.unit.health.damage = 90;
    bool observed = false;
    attack.combat_world.effect = [&](Stage step, const GameCore::Combat::Results&) {
        check(step != Stage::stats, "bound stats replace host step");
        if (step == Stage::weariness) check(!live.killed, "weariness precedes statistics");
        if (step == Stage::game_signal) observed = live.killed == 1;
    };
    check(attack.a.manager.Execute(attack.request) == ops::Result::continued && observed &&
          live.killed == 1 && stats.killed == INT32_MIN && attack.gameplay.calls == 602, "ordered live combat statistics");
}

void archive() {
    for (Id initial : {0, 90}) {
        Fixture f;
        auto& a = f.a;
        auto& d = f.d;
        d.unit.health.damage = initial;
        a.unit.operations.fortify_turns = a.unit.health.fortify_turns = 2;
        a.unit.operations.needs_movement_completion = true;
        a.maintenance.SetHiddenVisibility(true);
        Id rolled_damage = 0;
        f.combat_world.effect = [&](Stage step, const GameCore::Combat::Results& result) {
            f.stages.push_back(step);
            if (step == Stage::stats) rolled_damage = result.defense.damage_to;
        };
        std::ostringstream before, after;
        f.gameplay.Write(before);
        check(a.manager.Execute(f.request) == ops::Result::continued, "registry queue execution");
        f.gameplay.Write(after);
        check(fingerprint(before.str()) == 0x7ac305647ebf7ec3ull &&
              fingerprint(after.str()) == 0xd712b1f700b19907ull, "archived 18-byte RNG records");
        check(a.unit.operations.queue.empty() && !a.unit.operations.needs_movement_completion &&
              !a.unit.operations.fortify_turns && !a.unit.health.fortify_turns &&
              a.maintenance.hidden_visibility_forfeited && !a.move.hidden_visibility, "attack preparation");
        check(a.unit.operations.location == from && a.move.activity == ops::awake &&
              !a.move.remaining_q8 && !a.move.attacks_remaining && !a.unit.health.damage &&
              !a.group.formation.remaining_q8 && a.group.formation.has_moved, "archived movement");
        check(a.xp.points == (initial ? 4 : 3) && rolled_damage == (initial ? 41 : 29) &&
              d.unit.health.damage == (initial ? 100 : 29) && f.kills == (initial ? 1 : 0),
              "archived XP, damage and delayed death");
        check(f.gameplay.seed == 0x0b018ff3 && f.gameplay.calls == 602, "archived sync RNG");
        std::vector<Stage> expected{Stage::propose, Stage::forget};
        if (initial) expected.insert(expected.end(), {Stage::propose_melee, Stage::defeated,
            Stage::death_notice, Stage::forget_melee, Stage::kill_points});
        else expected.push_back(Stage::multiplayer_notice);
        expected.insert(expected.end(), {Stage::post_combat, Stage::weariness, Stage::stats,
            Stage::game_signal, Stage::player_signal});
        check(f.stages == expected, "lethal vs nonlethal effect order");
    }
}

struct AirFixture : Fixture {
    Participant i{grants.State(barbarian), barbarian, 10, from, promotions, *this};
    Participant aa{grants.State(barbarian), barbarian, 11, from, promotions, *this};
    std::vector<const Simulation::Movement::Unit*> nearby{};
    GameCore::Game::DiplomaticRelations contacts{64};
    GameCore::Map::Improvement::Builder build{cities, tiles};
    UnitPillage::World pillage{build, *this};
    GameCore::Player::Congress congress;
    Score::Player score;
    GameCore::Player::Stats stats{grants.State(0).treasury, congress};
    const GameCore::Map::IInstance::Plot* dest = grid.GetPlot(to);
    PlotYield::Plot& tile = tiles.plots.at(dest->index);
    GameCore::Unit::Operations::AirAttack air{combat_world};
    std::vector<Hash> hits;
    std::vector<std::pair<Hash, Id>> deaths;

    AirFixture() {
        grants.types.resize(2);
        a.move.domain = i.move.domain = 1;
        a.move.combat = a.unit.health.combat = 20;
        a.actor.target_air = true;
        i.move.activity = ops::intercept;
        aa.unit.health.anti_air_combat = 20;
        combat_world.actor = [&](const auto& u) -> Actor& {
            if (&u == &i.move) return i.actor;
            if (&u == &aa.move) return aa.actor;
            return &u == &a.move ? a.actor : d.actor;
        };
        combat_world.relations = &contacts;
        registry.RegisterAvailable({.pillage = &pillage, .ranged = &combat_world});
        check(combat_world.air_pillage == &pillage, "use shared pillage world for air orders");
        cities.plots.resize(grid.GetPlotCount());
        stats.score = &score;
        pillage.players[0].stats = &stats;
        placement.occupants = [&](PlotCoord location, Id layer) -> Simulation::Movement::Occupants {
            if (layer != d.move.layer) return {};
            if (location == to) return defenders;
            if (location == from) return nearby;
            return {};
        };
        check(registry.GetHandlerFromHash(GameCore::Unit::Operations::AirAttack::GetOperationHash()), "register air attack");
        registry.Bind(a.context);
        check(GameCore::Unit::Operations::AirAttack::MakeRequest(registry, to, request), "air request");
    }

    void Kill(Combat::MeleeUnit& victim, bool delay, Id killer) override {
        check(delay, "air death is delayed");
        deaths.emplace_back(victim.id, killer);
        victim.delayed_death = true;
        for (auto* member : {&a, &d, &i, &aa})
            if (&member->unit.health == &victim) member->unit.operations.delayed_death = true;
    }
    void DamageChanged(const Combat::MeleeUnit& victim, Id, Id, Id) override {
        hits.push_back(victim.id);
    }
};

void all_members() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r;
    w.SetCombatTypeFromMembers(nullptr);
    check(w.GetCombatTypeFromMembers(r) == Type::none, "no members");
    r.SetUnit(Slot::attacker, &f.a.actor);
    r.wmd = 4;
    w.SetCombatTypeFromMembers(&r);
    check(r.type == Type::air, "air domain takes priority over payload");
    f.a.move.domain = 2;
    check(w.GetCombatTypeFromMembers(r) == Type::icbm, "special type before ordinary targeting");
    r.wmd = UINT32_MAX;
    check(w.GetCombatTypeFromMembers(r) == Type::none, "missing defender");
    r.SetDistrict(Slot::defender, &f.district);
    check(w.GetCombatTypeFromMembers(r) == Type::ranged, "infer district target");

    r = f.units();
    r.type = Type(99);
    r.SetUnit(Slot::interceptor, &f.i.actor);
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    r.attack.maximum = r.defense.maximum = r.interceptor.hit.maximum = r.anti_air.hit.maximum = 100;
    std::vector<Hash> order;
    for (auto* member : {&f.a, &f.d, &f.i, &f.aa}) {
        member->unit.health.damage = 97;
        member->actor.retreat_when_killed = true;
    }
    for (auto* hit : {&r.attack, &r.defense, &r.interceptor.hit, &r.anti_air.hit}) {
        hit->damage_to = 12;
        hit->final_damage_to = 109;
    }
    r.anti_air.hit.damage_to = 4;
    w.find_retreat = [&](Actor& actor, bool test) {
        check(test, "generation tests relocation");
        order.push_back(actor.xp.state.unit.id);
        return &actor == &f.i.actor ? PlotCoord{-9999, -9999} : from;
    };
    check(!w.GenerateCombatResults(r, &f.gameplay) && f.gameplay.calls == 601 &&
          order == std::vector<Hash>{archer, warrior, 10, 11} && r.attack.GetFlag(0) && r.defense.GetFlag(0) &&
          r.interceptor.hit.GetFlag(0) && r.anti_air.hit.GetFlag(0) && r.attack.damage_to == 2 &&
          r.defense.damage_to == 2 && r.interceptor.hit.damage_to == 12 && r.anti_air.hit.damage_to == 2 &&
          r.defense.damage_from == -8 && r.attack.damage_from == 0,
          "all four retreat checks even on failure, first valid other member receives damage credit");
    r.SetUnit(Slot::attacker, nullptr);
    r.SetUnit(Slot::defender, nullptr);
    r.interceptor.hit.StoreHit({{}, 6, 103});
    r.anti_air.hit.StoreHit({});
    w.find_retreat = [&](Actor&, bool) { return from; };
    check(!w.GenerateCombatResults(r, nullptr) && r.anti_air.hit.damage_from == -2,
          "credit skips two empty slots and the retreating interceptor");

    r = f.units();
    r.type = Type::none;
    r.wmd = 1;
    r.SetUnit(Slot::interceptor, &f.i.actor);
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    r.anti_air.hit.maximum = r.interceptor.hit.maximum = r.attack.maximum = r.defense.maximum = 100;
    check(w.GenerateCombatResults(r, &f.gameplay, false) && r.type == Type::icbm &&
          r.wmd_status == WMDStatus::incapable && f.gameplay.calls == 602, "ICBM generator dispatch");
    order.clear();
    auto sent = std::make_shared<std::vector<unsigned>>();
    GameCore::Cache::Dispatcher::Register(0xc1300ee7, [sent](unsigned, const auto* data, auto*) {
        sent->push_back(data->kUnit1.GetID());
    }, {});
    GameCore::Cache::Dispatcher::Register(0x8256dbe1, [sent](unsigned event, auto*, const auto* report) {
        if (sent->size() == 3) {
            check(report->at(0x19cc5583) && report->at(0xffa71056) &&
                  report->at(0x82a7e998).AsInt() == int(Type::icbm) && report->at(0x1d6a8599).AsMap(),
                  "combat event includes visibility flags and anti-air member");
        }
        sent->push_back(event);
    }, {});
    w.report_visibility = [&](const GameCore::Combat::Results&, Id member) { order.push_back(member); };
    w.report_combat = [&](const GameCore::Combat::Results& out) {
        check(out.individual_placement && *sent == std::vector<unsigned>{archer, warrior, 10, 0x8256dbe1} &&
              order == std::vector<Hash>{0, 1, 2}, "visibility before report");
        order.push_back(3);
    };
    w.ResolveCombat(r);
    check(order == std::vector<Hash>{0, 1, 2, 3} && !f.a.move.attacks_remaining &&
          f.stages.back() == Stage::player_signal, "common accounting after ICBM resolution");
}

void district_strike() {
    Fixture f;
    auto& w = f.combat_world;
    std::optional<Id> buildings[1]{100};
    Hash keys[1]{8};
    GameCore::District::Combat state{200};
    CityDefenses defenses{false, {}, 0, 3, buildings, keys, [&](Hash) { return &state; }};
    f.city.buildings.SetBuildingLocation(0, f.grid.GetPlotIndex(from));
    f.city.turn.combat.Restore(defenses, f.city.buildings);
    CityRangeAttack::District source{{0, 8}, from, f.city, state, defenses, 2, true};
    CityRangeAttack::Manager strikes{f.sight, f.placement, f,
        [&](WorkerCityID) { return &source; }, [&](auto&) -> GameCore::Unit::Operations::Manager& { return f.d.manager; },
        [&](auto&) { return f.d.actor.xp; }};
    w.strikes = &strikes;
    auto& target = f.d.move;
    auto allowed = [&] { return w.CanAttackTarget(f.d.actor, &source, &target, Type::ranged); };
    check(allowed() && !w.CanAttackTarget(f.d.actor, &source, nullptr, Type::ranged) &&
          !w.CanAttackTarget(f.d.actor, nullptr, &target, Type::ranged), "district target and null checks");
    const auto domain = target.domain, formation = target.formation_class;
    target.domain = 1;
    check(!allowed(), "district excludes air");
    target.domain = domain;
    for (Id blocked : {1, 2}) {
        target.formation_class = blocked;
        check(!allowed(), "district excludes support and civilian formations");
    }
    target.formation_class = formation;
    state.outer_damage = 100;
    check(!allowed(), "district cannot attack with collapsed defenses");
    state.outer_damage = 0;
    f.site.owner = 0;
    f.district.strike = &source;
    GameCore::Combat::Results r{nullptr, &f.d.actor, nullptr, to};
    r.SetDistrict(Slot::attacker, &f.district);
    check(w.GenerateCombatResults(r, nullptr) && r.type == Type::ranged && r.defense.damage_to > 0 &&
          r.defense.xp == 2 && !r.attack.xp && r.attack.maximum == 200 && r.attack.outer_max == 100 &&
          r.defense.maximum == 100 && f.gameplay.calls == 601, "district result through shared dispatcher");
    GameCore::Random copy = f.gameplay;
    check(w.GenerateRangedCombatResults(&r, &copy) && copy.calls == 602 && f.gameplay.calls == 601,
          "district roll uses the requested stream");
    w.ResolveRangedCombat(r);
    check(f.d.unit.health.damage == r.defense.damage_to && !state.attacks_remaining, "district resolution");
    state.attacks_remaining = 1;
    f.d.move.activity = Fortify::sentry;
    r.defense.SetFlag(0, true);
    bool retreat = false;
    w.find_retreat = [&](Actor& defender, bool test) {
        retreat = !test && &defender == &f.d.actor;
        return Initialization::invalid;
    };
    w.ResolveCombat(r);
    check(retreat && !state.attacks_remaining && f.d.unit.health.damage == 2 * r.defense.damage_to &&
          f.d.move.activity == ops::awake && f.stages.back() == Stage::game_signal &&
          std::ranges::find(f.stages, Stage::player_signal) == f.stages.end(), "no unit attacker signal");
}

void war_targets() {
    Fixture f;
    auto& w = f.combat_world;
    f.a.unit.health.major = true;
    f.config.slots[barbarian].level = Initialization::major;
    f.target.owner = barbarian;
    f.placement.relations.alliance_types.assign(2016, -1);
    GameCore::Player::Diplomacy attacker, defender;
    MeleeOperations::War war{[&](Id p, Id) { return CityRangeAttack::Weariness{p ? defender : attacker, 0}; }};
    auto r = f.buildings();
    r.defense.SetID({PlayerTypes(0), f.damage.id, ComponentID::DISTRICT});
    war.ApplyWarWeariness(r, f.placement, &f.game);
    check(attacker.weariness[barbarian] == 32 && defender.weariness[0] == 32,
          "ranged uses live owner and foreign rate for district");
    r.type = Type::air;
    r.SetDistrict(Slot::defender, nullptr);
    war.ApplyWarWeariness(r, f.placement, &f.game);
    check(attacker.weariness[barbarian] == 64 && defender.weariness[0] == 64, "air versus owned plot");
    f.target.owner = -1;
    war.ApplyWarWeariness(r, f.placement, &f.game);
    check(attacker.weariness[barbarian] == 64, "no weariness versus unowned plot");
    r = f.buildings();
    r.type = Type::bombard;
    w.war = &war;
    w.ResolveCombat(r);
    check(attacker.weariness[barbarian] == 96 && defender.weariness[0] == 96 &&
          f.stages.back() == Stage::game_signal, "bombard resolution uses district diplomacy");
}

void era_anti_air() {
    Fixture f;
    Components::Context context;
    Components::Game registry{context, {}};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    people.current_era = 1;
    f.config.eras = {{0, 0}, {GameCore::Utilities::MakeHash("ERA_ATOMIC"), 1}};
    registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    registry.eras_index = 0;

    f.game.components = &registry;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, {.unit_grants = &f.grants}};
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"Type", "ANTIAIR"}, {"AtomicEraAmount", "64"}};
    GameEffects::Effects::AdjustUnitCombatStrengthForEra effect;
    check(effect.Initialize({effects, std::make_shared<Modifiers::DefinitionRef>(definition), {}}) && effect.Apply(&f.a.unit) && f.a.actor.anti_air_modifier == 64 &&
          effect.Remove(&f.a.unit) && !f.a.actor.anti_air_modifier, "era modifier uses live anti-air actor");
}

void air_orders() {
    AirFixture f;
    auto& a = f.a;
    auto& w = f.combat_world;
    auto& h = f.air;
    auto& order = f.request;
    check(GameCore::Unit::Operations::AirAttack::GetOperationHash() == 0x1f633b1e && h.hash == 0x1f633b1e &&
          h.GetType() == -1 && GameCore::Unit::Operations::AirAttack::Create(w)->hash == h.hash &&
          GameCore::Unit::Operations::AirAttack::GetOperationType(a.context) == 27 && order.runtime_id == 27 &&
          order.parameters->target == to, "air handler and synthetic runtime slot");
    auto p = h.MakeParameters();
    check(dynamic_cast<GameCore::SharedParameters::SingleLocation*>(p.get()) && !p->target.IsValid(),
          "air SingleLocation");
    Orders none{{}};
    Registry missing{none};
    check(!GameCore::Unit::Operations::AirAttack::Register(missing, w) && !GameCore::Unit::Operations::AirAttack::MakeRequest(missing, from, order) &&
          order.parameters->target == to, "air missing definition");
    a.move.domain = 2;
    check(!h.CanStart(a.manager, order, from, true), "non-air domain");
    a.move.domain = 1;
    a.move.combat = a.move.ranged_combat = 0;
    check(!h.CanStart(a.manager, order, from, true), "noncombat plane");
    a.move.combat = 20;
    a.move.ranged_combat = 25;
    a.unit.range = 0;
    check(h.CanStart(a.manager, {}, from, true) && !h.CanStart(a.manager, order, to, false) &&
          !h.CanStart(a.manager, {}, from, false), "visible only, distance and absent target");
    a.unit.range = 1;
    a.unit.vision.plots.clear();
    check(h.CanStart(a.manager, order, from, false), "air uses player visibility");
    Targets out;
    h.VisitNeighbor(a.actor, from, 0, *f.dest, out);
    check(out.plots.empty(), "neighbor range check");
    h.VisitNeighbor(a.actor, from, 1, *f.dest, out);
    check(out.any && out.plots == std::vector<Hash>{Hash(f.dest->index)} &&
          out.types == std::vector<Hash>{0x34fec04d}, "neighbor target marker");
    auto& vis = f.vision.EditVisibility(0);
    vis.SetGroupVisibilityCount(Visibility::combined, f.dest->index, 0);
    check(!h.CanStart(a.manager, order, from, false) && !h.CanStart(a.manager, {}, false, &out) &&
          out.any, "unseen target, empty scan leaves output alone");
    vis.SetGroupVisibilityCount(Visibility::combined, f.dest->index, 1);
    a.move.attacks_remaining = 0;
    check(!h.CanStart(a.manager, {}, false, &out) && !out.any && out.types == std::vector<Hash>{0},
          "candidate without an attack");
    UnitOperations::Results results;
    check(!a.manager.CanStart(ops::Operation{order.runtime_id}, {}, false, &results) &&
          results.arrays.at(0x7341ab55) == out.plots && results.arrays.at(0x257d8b5f) == out.types,
          "rejected air query still publishes candidates");
    ops::ProcessingData data;
    GameCore::Unit::Operations::Node node{order, 1, ops::intercept};
    check(!h.Update(a.manager, node, data) && data.done && !data.action &&
          a.move.activity == ops::intercept && f.gameplay.calls == 601, "failed update completes and restores patrol");
    check(a.manager.Execute(order) == ops::Result::rejected_removed && f.gameplay.calls == 601,
          "queue rejects exhausted attack");
    a.move.attacks_remaining = 1;
    a.move.activity = ops::intercept;
    a.move.move_after_attacking = 1;
    a.unit.operations.fortify_turns = 2;
    f.d.unit.operations.automation = 5;
    check(a.manager.Execute(order) == ops::Result::continued && a.unit.operations.queue.empty() &&
          a.move.activity == ops::intercept && a.unit.operations.fortify_turns == 2 &&
          !a.move.remaining_q8 && !a.move.attacks_remaining && f.d.unit.operations.automation == -1 &&
          f.d.unit.health.damage == 29 && f.gameplay.calls == 602 && f.gameplay.seed == 0x0b018ff3,
          "queued air strike clears automation, exhausts formation and restores patrol");
}

void air_targets() {
    AirFixture f;
    auto& w = f.combat_world;
    auto& a = f.a.actor;
    check(w.TestAirAttackInto(a, to) && w.TestAirAttackInto(a, 18, 13) &&
          w.TestAirAttackInto(a, f.dest) && !w.TestAirAttackInto(a, nullptr), "air test overloads");
    f.contacts.SetHasDeclaredFriendship(0, barbarian, true, 1);
    check(w.AreTeamsFriendly(a, barbarian) && !w.TestAirAttackInto(a, to) &&
          !w.AreTeamsFriendly(a, -1), "friendly target blocked before combat rules");
    f.contacts.SetHasDeclaredFriendship(0, barbarian, false, 2);
    f.game.lists.alive.push_back(1);
    f.placement.players[1].team = 0;
    f.contacts.permanent.at(f.contacts.index(1, barbarian)) = true;
    check(w.AreTeamsFriendly(a, barbarian), "permanent alliance through teammate");
    f.placement.players[0].team = -1;
    check(!w.AreTeamsFriendly(a, barbarian), "absent team checks direct pair");
    std::ranges::fill(f.placement.relations.war_types, -1);
    w.can_declare = [](Id, Id) { return true; };
    w.banned = [](Id, Hash) { return false; };
    check(w.TestAirAttackInto(a, to), "air preview includes legal declaration targets");
    std::ranges::fill(f.placement.relations.war_types, 0);
    f.defenders.clear();
    f.target.district = f.site;
    check(!w.TestAirAttackInto(a, to), "incomplete district");
    f.target.district->complete = true;
    check(w.TestAirAttackInto(a, to), "complete defensible district");
    f.target.district.reset();
    f.tile.owner = barbarian;
    check(!w.CanAttackPlot(nullptr, f.dest) && !w.CanAttackPlot(&a, nullptr) &&
          w.CanAttackPlot(&a, f.dest), "foreign owned plot");
    f.tile.impassable = true;
    check(!w.CanAttackPlot(&a, f.dest), "impassable plot");
    f.tile.impassable = false;
    f.tile.improvement = 1;
    f.cities.plots.at(f.dest->index).improvement_owner = barbarian;
    check(!w.CanAirPillage(a, 0, to), "ranged plane cannot pillage");
    f.a.move.bombard_combat = 26;
    f.a.unit.health.damage = 40;
    check(w.CanAirPillage(a, 10, to) && !w.CanAirPillage(a, 11, to) &&
          w.TestAirAttackInto(a, to), "incoming damage, ordinary threshold");
    f.a.unit.health.SetAdvancedPillaging(true);
    check(w.CanAirPillage(a, 59, to) && !w.CanAirPillage(a, 60, to), "advanced threshold");
    f.cities.plots.at(f.dest->index).improvement_owner = 0;
    check(!w.CanAirPillage(a, 0, to), "improvement owner distinct from plot owner");
    f.tile.improvement = -1;
    f.target.district = f.site;
    f.target.district_type = 1;
    f.target.district->defensible = false;
    f.target.district->complete = true;
    check(w.CanAirPillage(a, 0, to), "pillagable district");
    f.defs.districts[1].internal_only = true;
    check(!w.CanAirPillage(a, 0, to), "internal district");
}

void air_support() {
    AirFixture f;
    auto& w = f.combat_world;
    auto& u = f.aa.unit.health;
    u.formation = Combat::MilitaryFormation::corps;
    u.era = Combat::Era{3, 0};
    u.strength_per_era = 2;
    f.aa.actor.anti_air_modifier = -2;
    check(f.aa.actor.GetAntiAirCombat() == 33 && !f.d.actor.GetAntiAirCombat(), "anti-air corps and era");
    u.formation = Combat::MilitaryFormation::army;
    f.aa.actor.anti_air_modifier = 3;
    check(f.aa.actor.GetAntiAirCombat() == 36, "army has same anti-air increment");
    f.d.unit.health.anti_air_combat = 36;
    check(w.IsBetterAntiAirThan(nullptr, nullptr, nullptr) &&
          !w.IsBetterAntiAirThan(nullptr, &f.d.move, nullptr) &&
          !w.IsBetterAntiAirThan(&f.aa.move, &f.d.move, nullptr), "strict anti-air comparison");
    f.d.unit.health.damage = 20;
    check(w.IsBetterAntiAirThan(&f.aa.move, &f.d.move, &f.a.move), "air defense modifiers");
    f.nearby = {&f.i.move, &f.aa.move};
    auto best = [&](const Unit* excluded, Id defender, Hash flags) {
        return w.GetBestAntiAir(f.placement, to, excluded, defender, 0, &f.a.move, flags);
    };
    check(best(nullptr, -1, 1) == &f.d.move && best(&f.d.move, barbarian, 1) == &f.aa.move &&
          !best(&f.d.move, 0, 0) && !best(&f.d.move, -1, 0x40), "center priority, exclusion, owner and visibility");
    f.aa.move.embarked = true;
    check(!best(&f.d.move, -1, 0), "embarked support");
    f.aa.move.fight_while_embarked = true;
    f.aa.move.remaining_q8 = 0;
    check(best(&f.d.move, -1, 0) && !best(&f.d.move, -1, 4), "optional movement gate");
    GameCore::Combat::Results r{&f.a.actor, &f.d.actor, nullptr, {-9999,-9999}, Type::air};
    f.i.unit.operations.automation = 2;
    w.AddSupportMembers(&r, 0);
    check(r.interceptor.actor == &f.i.actor && r.anti_air.actor == &f.aa.actor &&
          f.i.unit.operations.automation == 2, "defender fallback, patrol and support exclusion");
    r.SetUnit(Slot::defender, nullptr);
    r.SetDistrict(Slot::defender, &f.district);
    w.AddSupportMembers(&r, 0);
    check(r.anti_air.actor == &f.d.actor && f.i.unit.operations.automation == -1, "district support disables automation");
    r.type = Type::ranged;
    w.AddSupportMembers(&r, 0);
    check(!r.interceptor.actor && !r.anti_air.actor, "clear support for ordinary ranged attacks");

    w.AddSupportMembers(nullptr, 0);
    f.i.move.activity = ops::intercept;
    f.i.unit.operations.automation = 2;
    f.a.move.domain = 2;
    r.type = Type::none;
    r.wmd = 7;
    w.AddSupportMembers(&r, 0);
    check(!r.interceptor.actor && r.anti_air.actor == &f.d.actor && r.type == Type::none &&
          f.i.unit.operations.automation == 2, "inferred ICBM skips patrol for district without changing type");
    r.SetDistrict(Slot::defender, nullptr);
    r.SetUnit(Slot::defender, &f.d.actor);
    f.d.unit.operations.location = PlotCoord::Default();
    w.AddSupportMembers(&r, 0);
    check(r.interceptor.actor == &f.i.actor && r.anti_air.actor == &f.aa.actor &&
          f.i.unit.operations.automation == 2, "unit target uses stored member location and both support slots");
    r.SetUnit(Slot::defender, nullptr);
    w.AddSupportMembers(&r, 0);
    check(!r.interceptor.actor && !r.anti_air.actor, "no target coordinate");
    r.location = to;
    r.type = Type::icbm;
    w.AddSupportMembers(&r, 0);
    check(!r.interceptor.actor && r.anti_air.actor == &f.d.actor, "ICBM location has only anti-air");
    r.SetUnit(Slot::attacker, nullptr);
    r.SetDistrict(Slot::attacker, &f.district);
    w.AddSupportMembers(&r, 0);
    check(!r.interceptor.actor && !r.anti_air.actor, "district attacker clears support");
}

void death_notification() {
    AirFixture f;
    auto& w = f.combat_world;
    auto r = f.units();
    Id calls = 0;
    w.unit_notification = [&](Id owner, Hash type, PlotCoord plot) {
        check(calls++ == 0 && owner == 0 && type == 0x3f11d594 && plot == to,
              "loss goes to victim owner at supplied combat location");
    };
    w.unit_killed = [&](const Actor& victim, const Actor* victor) {
        check(calls++ == 1 && &victim == &f.a.actor && victor == &f.d.actor,
              "unit killed follows the notification with victim first");
    };
    w.SendUnitDeathNotification(r, Slot::attacker, Slot::defender);
    check(calls == 2 && f.stages.empty(), "bound notification replaces reporting step");
    w.unit_notification = {};
    w.unit_killed = [&](const Actor& victim, const Actor* victor) {
        check(&victim == &f.d.actor && !victor && f.stages == std::vector{Stage::death_notice},
              "missing opposing unit preserves dispatch");
        ++calls;
    };
    w.SendUnitDeathNotification(r, Slot::defender, Slot::interceptor);
    check(calls == 3 && f.gameplay.calls == 601, "death reporting has no draw");
}

void interceptor_loss() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::interceptor, &f.i.actor);
    w.ResolveInterceptorKilledByAttacker(r);
    check(f.stages == std::vector{Stage::interceptor_defeated, Stage::interceptor_death_notice},
          "no relic for ordinary loss");
    f.stages.clear();
    w.unit_defeated = [&](Hash event, const Actor& victim, const Actor& victor) {
        check(event == 0x754cbd1b && &victim == &f.i.actor && &victor == &f.a.actor,
              "interceptor defeat event identity");
        f.i.unit.religion.SetRelicUponDeath(Id(Relics::governor));
    };
    w.unit_killed = [&](const Actor& victim, const Actor* victor) {
        check(&victim == &f.i.actor && victor == &f.a.actor, "interceptor loss signal");
        f.stages.push_back(Stage::game_signal);
    };
    w.ResolveInterceptorKilledByAttacker(r);
    check(f.stages == std::vector{Stage::create_relic, Stage::interceptor_death_notice, Stage::game_signal}
          && f.gameplay.calls == 601, "event precedes relic check and loss notification");
}

void attacker_interception_loss() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::interceptor, &f.i.actor);
    f.a.unit.religion.SetRelicUponDeath(Id(Relics::martyred_apostle));
    w.ResolveAttackerKilledByInterceptor(r);
    check(f.stages == std::vector{Stage::attacker_defeated, Stage::attacker_death_notice},
          "martyr source does not qualify for an air loss");
    f.stages.clear();

    GameCore::Unit::Manager lifetime{f.cities};
    GameCore::XP2::Unit::Commands::Manager commands;
    ReligiousActions::Rules actions{lifetime, f, commands};
    MeleeOperations::ReligiousCombat religious{actions};
    w.religious = &religious;
    GameCore::Player::CulturalIdentity owner{0};
    Identity::Context context;
    Governors::Rules rules;
    GameCore::Player::Governors governors{owner, context, rules};
    governors.instances[1].type = 7;
    Relics::Rules definitions{4, {0}, {{4, 7, "governor"}}, {{8, 4}}};
    definitions.buildings.resize(1);
    Relics::Culture culture{f.gameplay, definitions};
    GameCore::City::Buildings buildings{{{13}}};
    Relics::Buildings sites[]{{f.city.identity, buildings, {{0, {{8}}}}, {}, &governors}};
    Relics::Player player{f.grants.State(0).religion, f.grid, culture, sites};
    actions.relics = [&](Id id) -> const Relics::Player& {
        check(id == 0 && f.stages.empty(), "attacker relic first");
        return player;
    };
    f.a.unit.religion.SetRelicUponDeath(Id(Relics::governor));
    w.unit_defeated = [&](Hash event, const Actor& victim, const Actor& victor) {
        check(event == 0x754cbd1b && &victim == &f.a.actor && &victor == &f.i.actor &&
              culture.works.size() == 1 && sites[0].GetGreatWorkInSlot(0, 0) == 0,
              "live relic placed before defeat event");
        f.stages.push_back(Stage::attacker_defeated);
    };
    w.ResolveAttackerKilledByInterceptor(r);
    check(f.stages == std::vector{Stage::attacker_defeated, Stage::attacker_death_notice}
          && f.gameplay.calls == 602 && f.gameplay.seed == 0x0b018ff3,
          "single relic draw and no multiplayer notice for the interceptor");
}

void nonfatal_interception() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::interceptor, &f.i.actor);
    f.i.unit.operations.location = {1, 3};
    Id notices = 0;
    w.unit_notification = [&](Id owner, Hash type, PlotCoord p) {
        check(owner == barbarian && type == 0x1ed7d191 && p == PlotCoord{1, 3} &&
              f.stages.back() == Stage::interception, "live interceptor location after status");
        ++notices;
    };
    f.config.game_mode = 0xe9685ee7;
    w.ResolveNonFatalAttackerInterception(r);
    check(!notices, "no single-player interceptor notification");
    f.config.game_mode = 0x0c67cee3;
    w.ResolveNonFatalAttackerInterception(r);
    check(notices == 1 && f.stages == std::vector{Stage::interception, Stage::interception}
          && f.gameplay.calls == 601 && f.deaths.empty(), "hotseat interceptor survives");
}

void attacker_anti_air_loss() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    f.config.game_mode = 0xe9685ee7;
    w.ResolveAttackerKilledByAntiAir(r);
    check(f.stages == std::vector{Stage::attacker_defeated, Stage::attacker_death_notice},
          "single-player attacker death only");
    f.stages.clear();
    f.a.unit.religion.SetRelicUponDeath(Id(Relics::governor));
    f.config.game_mode = 0x0c67cee3;
    std::vector<Hash> order;
    w.unit_notification = [&](Id owner, Hash type, PlotCoord p) {
        check((owner == 0 && type == 0x3f11d594 && p == to) ||
              (owner == barbarian && type == 0x1ed7d191 && p == PlotCoord{3, 4}),
              "owner and location for each notice");
        order.push_back(type);
    };
    w.unit_killed = [&](const Actor& victim, const Actor* victor) {
        check(&victim == &f.a.actor && victor == &f.aa.actor, "anti-air receives credit");
        order.push_back(1);
        f.aa.unit.operations.location = {3, 4};
    };
    w.ResolveAttackerKilledByAntiAir(r);
    check(f.stages == std::vector{Stage::create_relic, Stage::attacker_defeated} &&
          order == std::vector<Hash>{0x3f11d594, 1, 0x1ed7d191} && f.gameplay.calls == 601,
          "attacker relic before event, then loss notice, game signal and multiplayer report");
}

void nonfatal_anti_air() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    f.config.game_mode = 0xe9685ee7;
    w.ResolveNonFatalAttackerAntiAir(r);
    check(f.stages == std::vector{Stage::anti_air}, "single-player status only");
    f.config.game_mode = 0x0c67cee3;
    w.ResolveNonFatalAttackerAntiAir(r);
    check(f.stages == std::vector{Stage::anti_air, Stage::anti_air, Stage::anti_air_multiplayer_notice},
          "hotseat anti-air notification fallback");
    Id notices = 0;
    w.unit_notification = [&](Id owner, Hash type, PlotCoord p) {
        check(owner == barbarian && type == 0x1ed7d191 && p == from, "anti-air location");
        ++notices;
    };
    w.ResolveNonFatalAttackerAntiAir(r);
    check(notices == 1 && f.stages.back() == Stage::anti_air && f.gameplay.calls == 601 &&
          f.deaths.empty() && !f.aa.xp.points, "nonfatal anti-air report grants no XP");
}

void air_support_resolution() {
    // A subscriber changes the maximum after the resolver has attributed the loss.
    struct ChangedMaximum : AirFixture {
        void DamageChanged(const Combat::MeleeUnit& victim, Id now, Id old, Id maximum) override {
            AirFixture::DamageChanged(victim, now, old, maximum);
            if (&victim == &d.unit.health) a.unit.health.max_damage = 95;
        }
    } f;
    auto& w = f.combat_world;
    auto r = f.units();
    r.type = Type::air;
    r.SetUnit(Slot::interceptor, &f.i.actor);
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    f.i.unit.health.barbarian = f.d.unit.health.barbarian = false;
    f.a.unit.health.damage = 90;
    r.attack.damage_to = 10;
    r.defense.damage_to = 1;
    r.interceptor.hit.damage_to = 2;
    r.interceptor.hit.damage_from = 5;
    r.anti_air.hit.damage_from = 5;
    r.interceptor.hit.xp = 2;
    r.anti_air.hit.xp = 5;
    r.attack.xp = 3;
    r.defense.xp = 4;
    bool dispatched = false;
    w.unit_killed = [&](const Actor& victim, const Actor* victor) {
        check(&victim == &f.a.actor && victor == &f.aa.actor &&
              f.hits == std::vector<Hash>{warrior, archer, 10} && f.i.xp.points == 2 &&
              !f.d.xp.points && f.awards == std::vector<std::pair<Id, Id>>{{barbarian, 2}},
              "support result follows interceptor XP and precedes defender XP");
        dispatched = true;
    };
    w.ResolveAirUnitVsUnitCombat(r);
    check(dispatched && f.stages == std::vector{Stage::interception, Stage::interceptor_multiplayer_notice,
              Stage::attacker_defeated, Stage::attacker_death_notice, Stage::anti_air_multiplayer_notice} &&
          f.awards == std::vector<std::pair<Id, Id>>{{barbarian, 2}, {barbarian, 4}, {0, 3}} &&
          f.d.xp.points == 4 && !f.a.xp.points && !f.aa.xp.points && f.gameplay.calls == 601,
          "support notices use pre-callback threshold, no primary notice after a support loss");

    AirFixture district;
    r = district.buildings();
    r.type = Type::air;
    r.SetUnit(Slot::interceptor, &district.i.actor);
    r.SetUnit(Slot::anti_air, &district.aa.actor);
    r.attack.damage_to = r.interceptor.hit.damage_from = 100;
    r.defense.damage_to = 3;
    district.combat_world.ResolveAirUnitVsDistrictCombat(r);
    check(district.stages == std::vector{Stage::attacker_defeated, Stage::attacker_death_notice}
          && district.hp == 3, "interceptor loss credit skips anti-air and preserves district damage");

    AirFixture location;
    r = GameCore::Combat::Results{&location.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::interceptor, &location.i.actor);
    r.SetUnit(Slot::anti_air, &location.aa.actor);
    r.attack.damage_to = r.interceptor.hit.damage_from = r.interceptor.hit.damage_to = 100;
    location.combat_world.ResolveAirUnitVsLocationCombat(r);
    check(location.deaths == std::vector<std::pair<Hash, Id>>{{archer, -1}, {10, barbarian}} &&
          location.stages == std::vector{Stage::interceptor_defeated, Stage::interceptor_death_notice},
          "simultaneous loss reports the interceptor first and suppresses later support");
}

void unit_proposals() {
    AirFixture f;
    auto& world = f.combat_world;
    auto r = f.units();
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, {.unit_grants = &f.grants}};
    auto& proposals = effects.GetCombatProposals();
    auto expected = Combat::CombatType::ranged;
    int proposed = 0, forgotten = 0;
    proposals.proposed = [&](Hash, GameEffects::ProposedCombat& proposal) {
        check(proposal.type == expected && proposal.attacker == &f.a.unit.health &&
              proposal.defender == &f.d.unit.health && proposal.plot == f.dest, "unit combat proposal inputs");
        proposal.attack = 5;
        proposal.defense = 2;
        ++proposed;
    };
    proposals.destroyed = [&](Hash, auto&) {
        check(proposed == forgotten + 1 && proposals.GetCollection().empty(), "forget each combat exactly once");
        ++forgotten;
    };
    world.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == 5 * 256 && r.defense.strength.modifier_q8 == 2 * 256 &&
          forgotten == 1, "ranged proposal adjusts both sides");
    expected = Combat::CombatType::bombard;
    f.a.move.bombard_combat = 40;
    world.GenerateBombardUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -12 * 256 && r.defense.strength.modifier_q8 == 2 * 256 &&
          forgotten == 2, "bombard penalty and proposal stack");
    expected = Combat::CombatType::ranged;
    f.a.move.bombard_combat = 0;
    r.type = Type::air;
    world.GenerateAirUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == 5 * 256 && r.defense.strength.modifier_q8 == 2 * 256 &&
          forgotten == 3 && f.gameplay.calls == 601, "air proposal uses the resolved strike type without RNG");
}

void air_units() {
    AirFixture f;
    auto& w = f.combat_world;
    GameCore::Combat::Results r{&f.a.actor, &f.d.actor, nullptr, to, Type::air};
    GameCore::Combat::Results none;
    check(!w.GenerateAirCombatResults(nullptr, nullptr) && !w.GenerateAirCombatResults(&none, nullptr),
          "reject absent air members");
    f.a.unit.health.damage = 50;
    w.GenerateAirUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -10 * 256 && r.defense.damage_to == 25 &&
          !r.attack.damage_to && r.attack.final_damage_to == 50 && r.attack.xp == 3,
          "air strike accounts for wounds twice");
    f.a.unit.health.damage = 0;
    f.a.move.bombard_combat = 25;
    w.GenerateAirUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.base_q8 == 20 * 256 && r.defense.damage_to == 30 &&
          r.attack.xp == 4 && !r.retaliates, "tied land strike uses ordinary combat and XP");
    f.a.move.bombard_combat = 0;
    f.d.unit.health.anti_air_combat = 25;
    check(w.GenerateAirCombatResults(&r, nullptr) && r.defense.strength.base_q8 == 25 * 256 &&
          r.defense.damage_to == 30 && r.defense.damage_from == 30 && !r.retaliates,
          "ground anti-air returns damage despite retaliation flag");
    f.d.move.domain = 1;
    f.grants.types[0].promotion_class = "PROMOTION_CLASS_AIR_FIGHTER";
    check(w.GenerateCombatResults(r, &f.gameplay) && r.type == Type::air && r.retaliates &&
          r.attack.strength.base_q8 == 20 * 256 && r.defense.strength.base_q8 == 20 * 256 &&
          r.defense.damage_to == 24 && r.attack.damage_to == 26 && f.gameplay.seed == 0x327884b0,
          "fighter ignores anti-air strength, both hits rolled");
    w.ResolveAirUnitVsUnitCombat(r);
    check(f.hits == std::vector<Hash>{warrior, archer} && f.a.unit.health.damage == 26 &&
          f.d.unit.health.damage == 24 && f.a.move.remaining_q8 == 0 && f.a.move.attacks_remaining == 1,
          "fighter damage order and formation movement before common accounting");
    AirFixture g;
    g.nearby = {&g.i.move, &g.aa.move};
    g.i.unit.operations.automation = 3;
    g.a.move.attacks_remaining = 2;
    GameCore::Combat::Results result;
    g.combat_world.effect = [&](Stage step, const GameCore::Combat::Results& current) {
        if (step == Stage::stats) result = current;
    };
    check(g.combat_world.AirAttackInto(g.a.actor, 18, 13) && g.gameplay.calls == 605 &&
          g.gameplay.seed == 0x5e7c62ae && result.interceptor.hit.damage_from == 24 &&
          result.interceptor.hit.damage_to == 26 && result.anti_air.hit.damage_from == 30 &&
          g.hits == std::vector<Hash>{warrior, archer, 10} && g.a.unit.health.damage == 54 &&
          g.i.unit.operations.automation == -1 && g.a.move.attacks_remaining == 1 &&
          !g.a.move.remaining_q8 && !g.aa.unit.health.damage, "four draws with support and direct attack");
    AirFixture lethal;
    lethal.d.unit.health.anti_air_combat = 25;
    lethal.a.unit.health.damage = 95;
    GameCore::Unit::Operations::Node node{lethal.request, 1, ops::intercept};
    ops::ProcessingData data;
    check(!lethal.air.Update(lethal.a.manager, node, data) && data.done &&
          lethal.deaths == std::vector<std::pair<Hash, Id>>{{archer, barbarian}} &&
          lethal.a.move.activity != ops::intercept, "dead attacker does not resume patrol");
}

void air_districts() {
    AirFixture f;
    auto& w = f.combat_world;
    f.target.district = f.site;
    f.target.district->complete = true;
    f.game.players[0].era = 2;
    f.game.players[barbarian].era = 4;
    f.a.move.bombard_combat = 30;
    auto r = f.buildings();
    r.type = Type::air;
    w.GenerateAirUnitVsDistrictCombatResults(r, nullptr);
    check(r.type == Type::air && r.defense.damage_to == 1 && r.defense.outer == 44 &&
          r.attack.era == 2 && r.defense.era == 4 && r.attack.xp == 3 &&
          !r.attack.damage_to && f.gameplay.calls == 601, "average air bombard");
    w.ResolveAirUnitVsDistrictCombat(r);
    check(f.wall == 44 && f.hp == 1 && f.damage_types == std::vector<Hash>{outer, garrison} &&
          f.a.xp.points == 3 && f.a.move.remaining_q8, "walls then garrison and XP");
    f.wall = f.hp = 0;
    check(!w.AirAttackInto(f.a.actor, nullptr) && w.AirAttackInto(f.a.actor, f.dest) &&
          f.wall == 38 && f.hp == 1 && f.gameplay.seed == 0x327884b0 && f.gameplay.calls == 603 &&
          !f.d.unit.health.damage && !f.a.move.attacks_remaining, "air attack district priority");
}

struct Arsenal {
    AirFixture& f;
    GameCore::Context::Instance* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    Test::DefinitionContext context;
    const GameCore::Game::GlobalParameters* previous_parameters = GameCore::Context::Globals::ms_pkParameters;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Game::Fallout::Manager fallout;
    GameCore::Definition::WMD* weapon;
    GameCore::Player::WMDs& inventory;
    static constexpr GameCore::WMDTypes type{0};

    static GameCore::Player::WMDs& bind(AirFixture& f) {
        auto& player = f.game.players[0];
        player.game = &f.game;
        player.id = 0;
        player.owned_wmds.reset(new GameCore::Player::WMDs(&player));
        player.m_pkWMDs = player.owned_wmds.get();
        return player.EditWMDs();
    }

    explicit Arsenal(AirFixture& fixture, int count)
        : f(fixture), context(f.game), fallout(f.grid), inventory(bind(f)) {
        context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        GameCore::Context::Globals::ms_pkParameters = &parameters;
        auto& rows = const_cast<GameCore::Definition::WMDCollection&>(GameCore::Definitions::GetWMDDefinitions());
        auto row = std::make_unique<GameCore::Definition::WMD>();
        weapon = row.get();
        row->SetWeaponType("WMD_TEST");
        row->SetCollectionIndex(0);
        row->SetBlastRadius(1);
        row->SetFalloutDuration(4);
        row->SetIsAffectUnits(false);
        row->SetIsAffectBuildings(false);
        row->SetIsAffectPopulation(false);
        row->SetIsAffectResources(false);
        row->SetIsAffectRoutes(false);
        row->SetIsAffectImprovements(false);
        rows.push_back(std::move(row));
        inventory.Initialize(f.game.GameGetPlayer(0));
        inventory.SetWeaponCount(type, count);
        f.game.map_instance = &f.arena;
        f.arena.fallout = &fallout;
        fallout.OnMapInitialized(&f.arena);
    }
    ~Arsenal() {
        f.game.map_instance = nullptr;
        f.arena.fallout = nullptr;
        GameCore::Context::Globals::ms_pkCurrentContext = previous;
        GameCore::Context::Globals::ms_pkParameters = previous_parameters;
    }
};

void blast_infrastructure() {
    AirFixture f;
    Arsenal stock{f, 5};
    stock.weapon->SetBlastRadius(0);
    stock.weapon->SetIsAffectBuildings(true);
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    transfers.damage = &f;
    f.tile.owner = 0;
    f.tile.city_id = f.city.key.id;
    f.cities.EditCityAttributes(*f.dest).SetOwningCity(f.city.key);
    f.arena.GetCityPlots().SetWorkingCity(to, f.city.key);
    auto& rows = const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    rows.push_back(std::make_unique<GameCore::Definition::District>());
    auto definition = std::make_unique<GameCore::Definition::District>();
    auto& district = *definition;
    district.SetCollectionIndex(1);
    district.SetIsInternalOnly(true);
    rows.push_back(std::move(definition));
    ZoningDefinition zoning[2]{};
    zoning[1].cost = 20;
    GameCore::Player::Districts player{zoning, {0, 20}};
    GameCore::City::Districts districts{player, f.tiles, {}, f.grid.GetPlotIndex(f.city.GetLocation())};
    DistrictConstruction::World sites{f.arenaLand, zoning};
    DistrictConstruction::Construction placement{sites, f.city};
    placement.Bind(districts);
    f.queue.districts_q8.resize(2);
    f.queue.district_multipliers_q8.assign(2, 256);
    f.queue.zoning_plots = {-1, -1};
    auto* unfinished = placement.Create(to, 1, false, false);
    check(unfinished, "place unfinished district");
    f.queue.SetZoningPlot(1, f.dest->index);
    f.queue.districts_q8[1] = 100;
    f.queue.entries = {{{ProductionKind::district, 1}, 0, f.dest->index}};
    const auto strike = [&] { return f.combat_world.DetonateWMD(PlayerTypes(0), stock.type, to); };
    check(strike() && !f.tile.district && f.queue.entries.empty() && !f.queue.districts_q8[1] &&
          f.damage_types.empty(), "unfinished district removed with its order and progress");
    auto* work = placement.Create(to, 1, true, false);
    check(work && work->combat, "place completed district");
    work->SetCost(20);
    f.damage.id = work->GetID();
    auto& damage = *work->combat;
    damage.garrison_max = 200;
    damage.outer_max = 100;
    BuildingWork construction;
    BuildingCompletion completion{.buildings = f.city.buildings, .game_era = 0, .work = &construction};
    BuildingDefinition building{};
    building.rules.cost = 40;
    building.completion = &completion;
    BuildingProduction production{{&building, 1}};
    f.queue.effects.buildings = &production;
    f.queue.buildings_q8.resize(1);
    f.city.buildings.SetBuildingLocation(0, f.dest->index);
    f.queue.entries = {{{ProductionKind::building, 0}}};
    check(strike() && f.city.buildings.IsPillaged(0) && !f.queue.buildings_q8[0] &&
          f.queue.entries.empty() && !work->IsPillaged() && f.damage_types.empty(),
          "internal district spared after building damage and cancellation");
    using Reports = std::vector<std::tuple<ComponentID, Hash, int, int>>;
    auto reports = std::make_shared<Reports>();
    GameCore::Cache::Dispatcher::Register(0xf74afc79, [reports](unsigned, const auto* event, auto*) {
        reports->emplace_back(event->kDistrict1, event->hSubType, event->iData1, event->iData2);
    }, {});
    const auto component = work->GetComponentID(f.tiles);
    district.SetIsInternalOnly(false);
    check(strike() && work->IsPillaged() && f.queue.districts_q8[1] == 15 * 256 &&
          damage.garrison_damage == 200 && damage.outer_damage == 100 &&
          *reports == Reports{{component, garrison, 200, 0}, {component, outer, 100, 0}} &&
          f.damage_types == std::vector<Hash>{garrison, outer} &&
          f.gameplay.calls == 601, "complete district pillage and ordered defense damage through owner roster");

    transfers.damage = nullptr;
    f.damage_types.clear();
    reports->clear();
    damage.garrison_damage = 32;
    damage.outer_damage = 17;
    damage.last_turn_damaged = 9;
    check(strike() && damage.garrison_damage == 200 && damage.outer_damage == 100 &&
          damage.last_turn_damaged == 9 && f.damage_types.empty() &&
          *reports == Reports{{component, garrison, 200, 32}, {component, outer, 100, 17}},
          "blast reports both defense changes without a city transfer observer");
    check(strike() && reports->size() == 2 && f.gameplay.calls == 601 && f.gameplay.seed == 0xb3d48262,
          "unchanged defenses send no further reports or consume gameplay RNG");
}

void blast_espionage() {
    AirFixture f;
    Arsenal stock{f, 1};
    stock.weapon->SetIsAffectUnits(true);
    f.processor.turn = 12;
    Components::Context context;
    Components::Game components{context, {}};
    components.AddComponent(std::make_unique<GameCore::Game::DiplomaticRelations>(64), "DiplomaticRelations");
    components.relations_index = 0;
    auto& relations = *GameCore::Game::DiplomaticRelations::Edit(components);
    GameCore::Player::Diplomacy players[2];
    for (int i : {0, 1}) {
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    relations.SetIsAllied(0, 1, 0, 10);
    f.game.components = &components;
    f.game.allocation.push_back(1);
    f.processor.players[1].alive = f.processor.players[1].valid = true;
    f.game.players[1].game = &f.game;
    f.game.players[1].id = 1;
    Participant ally{f.grants.State(1), 1, 99, to, f.promotions, f};
    // Only the active mission needs orders. The idle ally has no combat actor binding.
    auto& capital = f.cities.players[1].cities.try_emplace(43, WorkerCityID{1, 43},
                                                           f.grants.State(1).religion).first->second;
    capital.identity.location = {3, 3};
    capital.identity.capital = true;
    f.game.players[1].city_order = {43};
    f.city.identity.capital = true;
    f.game.players[0].city_order = {42};
    f.grants.types[0].hash = 12345;
    TrainingDistricts training{f.grid, {}};
    TeleportOperations::World placement{f.arenaLand, training};
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, f.contacts, sessions, 0};
    SpyOperations::Types types{f.rows, {}};
    GameCore::Rules::Espionage::Shared::Instance missions{placement, contacts, types, f.registry, 12, 3};
    UnitOperations::Worlds worlds{.spies = &missions};
    f.game.operation_worlds = &worlds;
    SpyUnit allied{ally.xp};
    GameCore::Player::Espionage allied_records{1};
    missions.units[1].try_emplace(99, allied, types);
    missions.players.emplace(1, allied_records);
    allied_records.city_at = [&](PlotCoord p) {
        check(p == capital.GetLocation(), "ally returns to own capital");
        return std::optional{capital.key};
    };
    allied_records.destroy = [&](SpyUnit& unit, bool delayed, Id killer) {
        check(&unit == &allied && delayed && killer == -1, "allied spy removal");
    };
    f.grants.occupants.AddUnit({PlayerTypes(1), 99, ComponentID::UNIT}, to, 2, f.grid);
    SpyUnit spy{f.a.xp};
    GameCore::Player::Espionage records{0};
    auto& mission = missions.units[0].try_emplace(archer, spy, types).first->second;
    mission.SetOperation(0x10000001);
    check(f.a.unit.operations.espionage_operation == 1, "active espionage operation");
    f.a.move.domain = 2;
    auto& origin = f.tiles.plots.at(f.grid.GetPlotIndex(from));
    origin.owner = 0;
    origin.city_id = 42;
    ops::MoveServices moves{f.a.player, f};
    f.a.manager.moves = &moves;
    placement.placement = [&](auto&) -> const GameCore::Rules::Players::Shared::Instance& { return f.placement; };
    moves.ordinary.report_move = [](auto&, auto) {};
    moves.ordinary.update_sight = [](auto&, auto) {};
    moves.ordinary.improvement_moved = [](auto&, auto) {};
    moves.ordinary.fortification_grants = [](auto) { return std::vector<Id>{}; };
    moves.ordinary.aftermath = [](auto&, auto, auto) {};
    missions.players.emplace(0, records);
    records.city_at = [&](PlotCoord p) {
        check(p == f.city.GetLocation(), "spy returns to capital");
        return std::optional{f.city.key};
    };
    bool destroyed = false;
    records.destroy = [&](SpyUnit& unit, bool delayed, Id killer) {
        destroyed = &unit == &spy && delayed && killer == -1 && records.off_map.size() == 1 &&
                    f.a.unit.operations.espionage_operation == -1 && !f.events.empty();
    };
    f.grants.occupants.AddUnit({PlayerTypes(0), archer, ComponentID::UNIT}, from, 2, f.grid);
    f.grants.occupants.AddUnit({PlayerTypes(barbarian), warrior, ComponentID::UNIT}, to, 2, f.grid);
    bool signaled = false;
    auto used = f.game.GetSignals().nuke_used.Subscribe([&](int, PlotCoord, int) {
        signaled = destroyed && !f.a.unit.health.damage && f.d.unit.health.IsDead() &&
                   allied_records.off_map.size() == 1 && !ally.unit.health.damage &&
                   stock.fallout.GetFalloutTurnsRemaining(f.dest->index) == 4;
    });
    check(f.combat_world.DetonateWMD(PlayerTypes(0), stock.type, to) && signaled,
          "enemy spy hit and friendly spy evacuated before signal");
    const auto& evacuated = allied_records.off_map.front();
    check(evacuated.m_iOldUnitID == 99 && evacuated.m_iReturnTurn == 13 &&
          evacuated.m_kReturnLocation == capital.GetLocation() && evacuated.m_eReturnCityOwner == PlayerTypes{1},
          "idle ally returns to its own capital without an operation manager");
    const auto& record = records.off_map.front();
    check(record.m_iOldUnitID == archer && record.m_eUnitTypeHash == 12345 &&
          record.m_iReturnTurn == 13 && record.m_kReturnLocation == f.city.GetLocation() &&
          f.gameplay.calls == 601, "off-map identity and next-turn return without RNG");
    f.game.operation_worlds = nullptr;
    f.game.components = nullptr;
}

void blast_war() {
    AirFixture f;
    Arsenal stock{f, 2};
    GameCore::Diplomacy::Manager sessions;
    Components::Context parent;
    Components::Game components{parent, {}};
    components.AddComponent(std::make_unique<GameCore::Game::Fallout::Manager>(f.grid), "Fallout");
    components.fallout_index = 0;
    f.game.components = &components;
    auto& fallout = *GameCore::Game::Fallout::Manager::GetInstance(components);
    fallout.OnMapInitialized(&f.arena);
    GameCore::Player::Diplomacy players[3];
    Contact::Manager contacts{f.game, f.contacts, sessions, 0};
    GameCore::Player::Treasury money{0};
    TreasuryInputs gold;
    GameCore::Player::Resources resources{Economic{100}, {}};
    Deals::Treaties terms{f.contacts};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &state;
    terms.alive = f.game.lists.alive = {0, 1, 2};
    context.treaties = &terms;
    f.processor.turn = context.turn = 20;
    for (int id : f.game.lists.alive) {
        f.config.slots[id].level = Initialization::major;
        f.processor.players[id].alive = f.processor.players[id].valid = true;
        players[id].player = id;
        f.contacts.players[id] = &players[id];
        context.players.emplace(id, Deals::Player{money, gold, resources});
        sessions.players[id] = {};
    }
    context.players.at(0).team = context.players.at(2).team = 0;
    sessions.local_player = 0;
    sessions.ever_alive = f.game.lists.alive;
    wars.contacts = &contacts;
    wars.Bind(sessions);
    contacts.Meet(0, 1, nullptr, {});
    f.tile.owner = 1;
    f.tiles.plots.at(f.grid.GetPlotIndex(from)).owner = 2;
    auto order = std::make_shared<std::vector<int>>();
    GameCore::Cache::Dispatcher::Register(0x9cc603a8, [order](auto, auto*, auto*) { order->push_back(2); }, {});
    wars.declared = [&](int attacker, int defender, unsigned type, bool joint) {
        check(attacker == 0 && defender == 1 && type == Diplomacy::War::surprise && !joint,
              "individual surprise war");
        order->push_back(3);
    };
    bool before = false;
    auto used = f.game.GetSignals().nuke_used.Subscribe([&](int, PlotCoord, int) {
        order->push_back(1);
        before = !f.contacts.IsAtWar(0, 1) && fallout.GetFalloutTurnsRemaining(f.dest->index) == 4 &&
                 stock.fallout.GetFalloutTurnsRemaining(f.dest->index) == 0;
    });
    check(f.combat_world.DetonateWMD(PlayerTypes(0), stock.type, to) && before &&
          f.contacts.IsAtWar(0, 1) && players[0].at_war[1] && players[1].at_war[0] &&
          !f.contacts.IsAtWar(0, 2) && *order == std::vector<int>{1, 2, 3},
          "signal then report before surprise war, teammate excluded");
    check(f.combat_world.DetonateWMD(PlayerTypes(0), stock.type, to) &&
          f.contacts.war_types.at(f.contacts.index(0, 1)) == int(Diplomacy::War::surprise) &&
          f.gameplay.calls == 601 && f.gameplay.seed == 0xb3d48262 &&
          *order == std::vector<int>{1, 2, 3, 1, 2}, "repeat blast retains war and RNG");
    f.game.player_lifecycle.diplomacy = nullptr;
    f.game.components = nullptr;
}

void blast_population() {
    AirFixture f;
    Arsenal arsenal{f, 1};
    arsenal.weapon->SetIsAffectPopulation(true);
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player acting{transfers, 0};
    CityTransfer::Roster roster{acting};
    roster.grants.statistics = &f.stats;
    f.tiles.players.slots[0] = {0, &f.viewer};
    f.defs.yields = {{PlotYield::food}};
    f.defs.terrain_changes.push_back({100, {PlotYield::food, 1}});
    f.cities.yield_rules = &f.tiles;
    auto& other = f.cities.players.at(0).cities.try_emplace(43, WorkerCityID{0, 43},
                                                            f.grants.State(0).religion).first->second;
    std::map<Hash, std::vector<WorkerPlot>> plots;
    f.cities.workers = [&](GameCore::City::Instance& city) {
        return WorkerInputs{.plots = plots.at(city.key.id), .food_surplus_q8 = [] { return 0; }};
    };
    const auto prepare = [&](GameCore::City::Instance& city, PlotCoord center, std::initializer_list<int> directions) {
        city.identity.location = center;
        city.city.population = 6;
        city.faith.Initialize(city.view);
        city.citizens.Initialize(city, 1);
        auto& workers = plots[city.key.id];
        workers.resize(city.citizens.plots.size());
        for (auto& row : workers) row.present = false;
        workers[0].location = center;
        for (int direction : directions) {
            const auto location = f.grid.GetAdjacentPlotLocation(to, direction);
            const int index = FoundCity::CityHexspace::GetCityIndexFromPlot(f.grid, city, location);
            workers.at(index) = WorkerPlot{.location = location};
            city.citizens.plots.at(index).ordinary = 1;
            ++city.citizens.assigned;
            f.tiles.plots.at(f.grid.GetPlotIndex(location)).terrain = 0;
            f.cities.EditCityAttributes(*f.grid.GetPlot(location)).SetOwningCity(city.key);
            f.arena.GetCityPlots().SetWorkingCity(location, city.key);
        }
        city.citizens.unassigned = 6 - city.citizens.assigned;
    };
    prepare(f.city, {18, 11}, {0, 1});
    prepare(other, {18, 15}, {3});
    f.tile.owner = barbarian;
    PlotYield::DistrictState center{0, true};
    f.tile.district = &center;
    bool signaled = false;
    auto used = f.game.GetSignals().nuke_used.Subscribe([&](Id, PlotCoord, Id) {
        signaled = f.stats.GetWMDCityHits() == 1 && f.city.city.population == 4 && other.city.population == 5;
    });
    check(f.combat_world.DetonateWMD(PlayerTypes(0), arsenal.type, to) && signaled,
          "foreign center counted and worker losses aggregated by city before blast signal");
    roster.grants.statistics = nullptr;
}

void strike_orders() {
    struct StrikeFixture : AirFixture {
        int blockers = 0;
        void UpdateEndTurnBlockingState(Id owner) override {
            check(owner == 0, "strike operation owner");
            ++blockers;
        }
    } f;
    Arsenal stock{f, 2};
    stock.weapon->SetICBMStrikeRange(1);
    stock.weapon->SetBlastRadius(0);
    f.defenders.clear();
    auto& view = f.vision.EditVisibility(0);
    view.SetGroupRevealed(Visibility::combined, f.dest->index, true);
    using UnitStrike = GameCore::Unit::Operations::WMDStrike;
    const auto* operation = dynamic_cast<const UnitStrike*>(f.registry.GetHandlerFromHash(0x98eca9ea));
    ops::Request request;
    const UnitOperations::Arguments arguments{{0x53777b05, to.x}, {0x4a6c4a44, to.y},
        {0xdc096efa, stock.weapon->GetTypeHash()}, {UnitOperations::Key::modifiers, 17}};
    check(operation && f.registry.MakeRequest(0x98eca9ea, arguments, request), "registered unit strike");
    std::stringstream unit_bytes;
    UnitOperations::Codec codec{f.registry};
    codec.WriteRequest(unit_bytes, request);
    ops::Request decoded;
    codec.ReadRequest(unit_bytes, decoded);
    auto* params = operation->EditParameters(decoded.parameters.get());
    check(params && operation->GetParameters(params) == params && params->eWMDType == stock.type &&
          params->target == to && params->modifiers == 17 && unit_bytes.str().size() == 32,
          "unit strike request restores weapon hash, target and modifiers");
    ::Data::TypedVariantMap variants;
    for (auto [key, value] : arguments) variants.SetVariant(key, value);
    UnitStrike::ClassParameters native_unit;
    check(native_unit.Read(variants) && native_unit.target == to && native_unit.eWMDType == stock.type,
          "native unit arguments convert hash to index");
    std::stringstream unit_fields;
    Serialization::OStream unit_out{unit_fields, f.defs, {}};
    Serialization::IStream unit_in{unit_fields, f.defs, {}};
    native_unit.modifiers = params->modifiers;
    check(native_unit.Write(unit_out) && unit_fields.str() == unit_bytes.str().substr(12), "unit request payload");
    std::istringstream hash_field{unit_fields.str().substr(8)};
    Hash written;
    MessageStream::Read(hash_field, written);
    check(written == stock.weapon->GetTypeHash(), "unit stream writes weapon hash");
    native_unit.target = from;
    check(native_unit.Read(unit_in) && native_unit.target == to && native_unit.eWMDType == stock.type,
          "native unit stream restores location");
    auto& manager = f.a.manager;
    check(!manager.CanStart(decoded, {}, true), "incapable unit excluded");
    check(!operation->GetParameters(f.request.parameters.get()), "wrong operation payload rejected");
    f.grants.types[0].wmd_capable = true;
    f.a.move.domain = 2;
    f.a.unit.health.damage = 51;
    UnitOperations::Results results;
    check(manager.CanStart(decoded, {}, true) && !manager.CanStart(decoded, {}, false, &results) &&
          results.reports.at(0x87150719).front().reason == UnitOperations::Results::Report::Reason::too_damaged,
          "exclusion skips deployment health test");
    f.a.unit.health.damage = 0;
    stock.weapon->SetBlastRadius(1);
    check(manager.Execute(decoded) == ops::Result::rejected_removed && f.blockers == 1 &&
          stock.inventory.GetWeaponCount(stock.type) == 2 && f.gameplay.calls == 601, "blast radius rejects launch");
    stock.weapon->SetBlastRadius(0);
    stock.weapon->SetICBMStrikeRange(0);
    check(!manager.CanStart(decoded), "ICBM range enforced");
    f.a.move.domain = 1;
    check(manager.CanStart(decoded), "air strike uses unit range");
    f.a.move.domain = 2;
    stock.weapon->SetICBMStrikeRange(1);
    params->target = PlotCoord::Default();
    check(manager.CanStart(decoded, {}, false, &results) &&
          results.arrays.at(0x7341ab55) == std::vector<Hash>{Hash(f.dest->index)}, "unit target scan");
    params->target = to;
    view.SetGroupRevealed(Visibility::combined, f.dest->index, false);
    check(!manager.CanStart(decoded), "unrevealed strike");
    view.SetGroupRevealed(Visibility::combined, f.dest->index, true);
    int signals = 0;
    auto unit_strike = f.game.GetSignals().unit_wmd_strike.Subscribe([&](auto* unit, const auto* plot, int weapon) {
        check(unit == &f.a.unit && plot == f.dest && !weapon && stock.inventory.GetWeaponCount(stock.type) == 1 &&
              f.blockers == 1, "unit signal after combat before message blocker");
        ++signals;
    });
    check(manager.Execute(decoded) == ops::Result::continued && signals == 1 && f.blockers == 2 &&
          manager.GetQueue().empty() && !f.a.move.attacks_remaining, "registered operation completes");

    using CityStrike = GameCore::City::Commands::WMDStrike;
    CityTransfer::World transfers{f.cities};
    CityCommandRequests::World world{transfers};
    f.processor.phase = 0;
    f.processor.local_player = 0;
    f.processor.phases[0].segment->strategic = true;
    f.processor.players[0].active = true;
    PlotYield::DistrictState state{0};
    DistrictWork work{state, f.grid.GetPlotIndex(f.city.identity.location)};
    GameCore::District::Instance site{work, nullptr};
    GameCore::District::Combat combat{200};
    CityDefenses defenses{false, {}, 0, 20};
    CityRangeAttack::District center{{0, 8}, f.city.identity.location, f.city, combat, defenses};
    f.site.owner = 0;
    f.district.strike = &center;
    f.combat_world.launch_sites[&site] = &f.district;
    auto& silo = f.tiles.plots.at(f.grid.GetPlotIndex(from));
    silo.improvement = 0;
    auto improvement = std::make_unique<GameCore::Definition::Improvement>();
    auto* row = improvement.get();
    row->SetImprovementType("IMPROVEMENT_SILO");
    row->SetCollectionIndex(0);
    row->SetWeaponSlots(0);
    const_cast<GameCore::Definition::ImprovementCollection&>(GameCore::Definitions::GetImprovementDefinitions())
        .push_back(std::move(improvement));
    int reports = 0, blockers = 0;
    transfers.effects.update_blocking = [&](int owner) {
        check(!owner && signals == 2, "city blocker follows strike signal");
        ++blockers;
    };
    world.context = [&](GameCore::City::Instance& city) {
        CityCommandContext ctx{transfers, city};
        ctx.combat = &f.combat_world;
        ctx.city_district = &site;
        ctx.report_command = [&](auto, auto, auto hash, auto) {
            check(hash == CityCommand::wmd_strike && !stock.inventory.GetWeaponCount(stock.type), "base strike report");
            ++reports;
        };
        return ctx;
    };
    const auto* handler = dynamic_cast<const CityStrike*>(world.handlers.GetHandlerFromHash(CityCommand::wmd_strike));
    check(handler && !handler->UpdatesEndTurnBlockingState(), "no extra handler blocker");
    auto fields = handler->MakeParameters();
    handler->SetParameters(from, fields.get());
    check(handler->GetParameters(fields.get())->source == from && !handler->EditParameters(fields.get())->target.IsValid(),
          "city source setter");
    variants.SetVariant(0xa7c79e07, 7);
    variants.SetVariant(0x24704b93, from.x);
    variants.SetVariant(0x3d6b7ad2, from.y);
    CityStrike::ClassParameters native_city;
    std::stringstream city_fields;
    Serialization::OStream city_out{city_fields, f.defs, {}};
    Serialization::IStream city_in{city_fields, f.defs, {}};
    check(native_city.Read(variants) && native_city.Write(city_out) && city_fields.str().at(8) == 7,
          "city stream uses raw weapon enum");
    native_city.eWMDType = stock.type;
    check(native_city.Read(city_in) && int(native_city.eWMDType) == 7 && native_city.source == to &&
          native_city.target == from, "native city stream restores both coordinates");
    const CityCommandRequests::Definitions defs{f.grants};
    CityCommandRequests::Request city;
    check(world.handlers.MakeRequest(CityCommand::wmd_strike,
          {{{0x53777b05, from.x}, {0x4a6c4a44, from.y}, {0x24704b93, to.x}, {0x3d6b7ad2, to.y},
            {0xa7c79e07, 0}, {0x97b20a17, 23}}, defs}, city), "city strike request");
    std::stringstream city_bytes;
    city.Write(city_bytes);
    GameCore::Messages::CityCommand message;
    message.target.Set(GameCore::PlayerTypes(0), f.city.key.id, GameCore::Player::ComponentID::Type(2));
    message.request.Read(city_bytes, world.handlers);
    auto command = message.request.Decode(&f.grid);
    check(command.modifiers == 23 && city_bytes.str().size() == 36, "city strike request round trip");
    auto ctx = world.context(f.city);
    auto commands = world.Manager(ctx);
    check(!commands.CanStart(command, true), "improvement needs weapon slots");
    ctx.city_district = nullptr;
    check(!commands.Start(command) && !reports && !blockers, "unbound center cannot dispatch combat");
    ctx.city_district = &site;
    row->SetWeaponSlots(1);
    silo.pillaged = true;
    message.Execute(world);
    check(!reports && !blockers && signals == 1, "pillaged silo rejects message");
    silo.pillaged = false;
    CityCommandResults choices;
    std::get<CityCommand::Strike>(command.parameters).target = PlotCoord::Default();
    check(!commands.CanStart(command) && commands.CanStart(command, false, &choices) &&
          choices.plots == std::vector<Hash>{Hash(f.dest->index)}, "city target scan requires output");
    auto city_strike = f.game.GetSignals().city_wmd_strike.Subscribe([&](auto* actor, const auto* plot, int weapon) {
        check(actor == &f.city && plot == f.dest && !weapon && reports == 1, "city signal after report");
        ++signals;
    });
    message.Execute(world);
    check(signals == 2 && blockers == 1 && f.gameplay.calls == 601 && f.gameplay.seed == 0xb3d48262,
          "district launch spends last weapon without unopposed damage draw");
    check(commands.CanStart(command, true) && !commands.CanStart(command, false, &choices) && choices.no_warheads,
          "empty inventory gates city execution only");
    check(!manager.CanStart(decoded, {}, false, &results) &&
          results.reports.at(0x87150719).back().reason == UnitOperations::Results::Report::Reason::no_warheads,
          "same empty inventory gates unit launch");
}

void icbm_deployments() {
    AirFixture f;
    Arsenal stock{f, 2};
    auto& world = f.combat_world;
    f.grants.types[0].wmd_capable = true;
    f.a.move.domain = 2;
    f.defenders.clear();
    UnitPillage::World pillage{f.arenaBuilder, f};
    auto* previous = std::exchange(f.game.GetSignals().pillage, &pillage);
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.arena.GetTerrainBuilder().world.routes = &routes;
    auto& road = pillage.routes.at(f.dest->index);
    road.type = f.tile.improvement = 0;
    int changes = 0;
    pillage.connectivity = [&](const auto& plot, Hash mask) {
        check(f.tile.pillaged && plot.index == f.dest->index && mask == 0x3f,
              "improvement precedes route connectivity change");
        ++changes;
    };
    int launches = 0;
    auto used = f.game.GetSignals().nuke_used.Subscribe([&](int, PlotCoord p, int) {
        ++launches;
        check(p == to && stock.inventory.GetWeaponCount(stock.type) == 2 - launches,
              "inventory spent before each launch signal");
    });
    int resolved = 0;
    auto combat_occurred = f.game.GetSignals().combat_occurred.Subscribe([&](const GameCore::Combat::Results& r) {
        ++resolved;
        check(launches == resolved && r.type == Type::icbm && r.wmd_status == WMDStatus::deployed &&
              (resolved == 1 ? r.attacker == &f.a.actor : r.attacking_district == &f.district),
              "combat signal follows detonation and identifies launcher");
    });
    check(world.WMDStrikeInto(&f.a.unit, to, stock.type) && resolved == 1 && !f.a.move.attacks_remaining,
          "unopposed unit launch costs one attack");
    check(!f.tile.pillaged && !road.IsRoutePillaged(), "disabled infrastructure survives");
    stock.weapon->SetIsAffectImprovements(true);
    stock.weapon->SetIsAffectRoutes(true);

    PlotYield::DistrictState state{0};
    DistrictWork work{state, f.grid.GetPlotIndex(from)};
    GameCore::District::Instance site{work, nullptr};
    GameCore::District::Combat combat{200};
    CityDefenses defenses{false, {}, 0, 20};
    CityRangeAttack::District source{{0, 8}, from, f.city, combat, defenses};
    f.site.owner = 0;
    f.district.strike = &source;
    world.launch_sites[&site] = &f.district;
    check(world.WMDStrikeInto(&site, from, to, stock.type) && resolved == 2 && f.gameplay.calls == 601,
          "unopposed district and unit launches require no damage draws");
    check(changes == 1 && road.IsRoutePillaged(), "district blast cuts the route once");
    f.arena.GetTerrainBuilder().world.routes = nullptr;
    f.game.GetSignals().pillage = previous;
}

void icbm() {
    AirFixture f;
    Arsenal stock{f, 4};
    auto& world = f.combat_world;
    world.Uninitialize();
    auto reports = std::make_shared<std::vector<unsigned>>();
    for (unsigned event : {0x45b517d6u, 0x754cbd1bu, 0x9cc603a8u}) {
        GameCore::Cache::Dispatcher::Register(event, [reports](unsigned id, const GameCore::Events::EventData1* data,
                                                              const Data::TypedVariantMap* parameters) {
            reports->push_back(id);
            if (id == 0x45b517d6)
                check(data->kLocation == to && (parameters->contains(0xf0548bb7) || parameters->contains(0xf343dc5a)),
                      "destroyed missile carries launch identity and target");
            if (id == 0x754cbd1b) check(data->kUnit1.GetID() == 11, "lethal blast report");
            if (id == 0x9cc603a8) check(!data->iData1 && !data->iData2 && data->kLocation == to, "detonation report");
        }, {});
    }
    const PlayerTypes owner{0}, any{-1}, enemy{barbarian};
    const auto weapon = stock.type;
    const auto count = [&] { return stock.inventory.GetWeaponCount(weapon); };
    GameCore::Combat::Results result;
    check(!world.GenerateICBMCombatResults(nullptr, true, true) &&
          !world.GenerateICBMCombatResults(&result, true, true) &&
          !world.GenerateCityICBMCombatResults(&result, true, true) &&
          !world.WMDStrikeInto(&f.a.unit, nullptr, weapon), "empty launch inputs");
    world.ResolveICBMCombat(result, 1);
    check(!world.DetonateWMD(owner, weapon, PlotCoord::Default()) &&
          !world.DetonateWMD(owner, GameCore::WMDTypes(-1), to) && count() == 4, "invalid strikes preserve inventory");

    f.a.move.domain = 2;
    f.grants.types[0].wmd_capable = true;
    result.SetType(Type::icbm);
    result.SetLocation(to);
    result.SetUnit(Slot::attacker, &f.a.actor);
    result.SetWMDType(weapon);
    check(world.GenerateICBMCombatResults(&result, false, true) && result.wmd_status == WMDStatus::deployed &&
          f.gameplay.calls == 601, "no anti-air consumes no roll");
    result.SetUnit(Slot::anti_air, &f.aa.actor);
    check(world.GenerateUnitICBMCombatResults(&result, true, false) && result.anti_air.hit.damage_from == 30 &&
          !result.attack.damage_to && result.defense.xp && !result.anti_air.hit.xp && f.gameplay.calls == 601,
          "unit ICBM only records support damage and defender XP");
    f.aa.unit.health.anti_air_combat = 90;
    check(world.GenerateICBMCombatResults(&result, false, true) && result.wmd_status == WMDStatus::intercepted &&
          f.gameplay.calls == 602, "one roll intercepts the missile");
    result.attack.SetExperience(3);
    world.ResolveUnitICBMCombat(result, 5);
    check(count() == 3 && f.a.xp.points == 3 && !f.a.unit.health.damage &&
          f.stages.back() == Stage::wmd_intercepted, "unit interception spends the weapon then awards XP");

    PlotYield::DistrictState state{0};
    DistrictWork work{state, f.grid.GetPlotIndex(from)};
    GameCore::District::Instance site{work, nullptr};
    GameCore::District::Combat combat{200};
    CityDefenses defenses{false, {}, 0, 20};
    CityRangeAttack::District source{{0, 8}, from, f.city, combat, defenses};
    f.site.owner = 0;
    f.district.strike = &source;
    world.launch_sites[&site] = &f.district;
    Combat::StrengthRules rules;
    check(rules.IsBetterAntiAirThan(nullptr, nullptr, &site, world) &&
          !rules.IsBetterAntiAirThan(nullptr, &f.aa.unit, &site, world), "empty anti-air comparisons");
    f.d.unit.health.anti_air_combat = 90;
    f.d.unit.health.damage = 50;
    check(!rules.IsBetterAntiAirThan(&f.aa.unit, &f.d.unit, nullptr, world) &&
          rules.IsBetterAntiAirThan(&f.aa.unit, &f.d.unit, &site, world), "strict ties and district defense modifiers");
    f.d.unit.health.damage = f.d.unit.health.anti_air_combat = 0;
    auto best = [&](PlayerTypes defender, unsigned flags) {
        return world.GetBestAntiAir(to, &f.d.unit, defender, owner, &site, flags);
    };
    f.grants.occupants.AddUnit({enemy, 11, ComponentID::UNIT}, from, 0, f.grid);
    check(best(any, 0) == &f.aa.unit && !best(owner, 0), "district search sees adjacent anti-air");
    f.d.unit.health.anti_air_combat = 20;
    f.grants.occupants.AddUnit({enemy, warrior, ComponentID::UNIT}, to, 0, f.grid);
    check(best(enemy, 0) == &f.d.unit, "center wins even over stronger adjacent unit and excluded argument");
    f.d.move.remaining_q8 = 0;
    check(best(enemy, 4) == &f.aa.unit, "movement option filters stationary anti-air");
    GameCore::Combat::Results city;
    city.SetType(Type::icbm);
    city.SetLocation(to);
    city.SetAltSourceLocation(from);
    city.SetDistrict(Slot::attacker, &f.district);
    city.SetWMDType(weapon);
    city.SetUnit(Slot::anti_air, &f.d.actor);
    check(world.GenerateCityICBMCombatResults(&city, true, false) && city.anti_air.hit.damage_from == 30 &&
          city.wmd_status == WMDStatus::deployed && !city.defense.xp && f.gameplay.calls == 602,
          "district ignores walls and grants no unit XP");
    city.wmd_status = WMDStatus::none;
    world.ResolveDistrictICBMCombat(city, 4);
    check(count() == 2 && f.stages.back() == Stage::wmd_intercepted, "district spends any failed deployment");
    f.d.unit.health.anti_air_combat = 90;
    bool reported = false;
    world.report_combat = [&](const auto& r) {
        reported = r.type == Type::icbm && r.alt_source == from && r.location == to &&
            r.attacking_district == &f.district && r.anti_air.actor == &f.d.actor && r.wmd_status == WMDStatus::intercepted;
    };
    check(world.WMDStrikeInto(&site, from, to, weapon) && reported && count() == 1 && f.gameplay.calls == 603,
          "district launch selects anti-air and resolves interception");
    world.report_combat = {};
    stock.weapon->SetIsAffectUnits(true);
    f.d.unit.health.ChangeWMDBlastResistance(50);
    std::vector<int> events;
    auto stockOrder = std::make_shared<std::vector<int>>();
    GameCore::Cache::Dispatcher::Register(0x23f12549, [stockOrder](unsigned, const auto* data, auto*) {
        stockOrder->push_back(data->iData2);
    }, {});
    auto inventory = f.game.GetSignals().wmd_count_changed.Subscribe([&](const auto*, int type, int delta) {
        check(type == 0 && delta == -1 && count() == 0, "spent stock before blast");
        stockOrder->push_back(-1);
        events.push_back(1);
    });
    stock.fallout.signal = [&](PlotCoord, int turns, bool) {
        check(turns == 4 && f.hits.empty() && *stockOrder == std::vector<int>{-1, 0},
              "stock signal and report precede fallout and unit damage");
        events.push_back(2);
    };
    auto used = f.game.GetSignals().nuke_used.Subscribe([&](int id, PlotCoord p, int type) {
        check(id == 0 && p == to && !type && f.d.unit.health.damage == 50 && f.aa.unit.health.IsDead(),
              "blast signal follows resisted and lethal hits");
        events.push_back(3);
    });
    check(world.DetonateWMD(owner, weapon, to) && !world.DetonateWMD(owner, weapon, to) &&
          events == std::vector<int>{1,2,2,2,2,2,2,2,3} && f.gameplay.calls == 603,
          "radius one fallout, ordered blast, empty inventory veto, no rolls");
    check(*reports == std::vector<unsigned>{0x45b517d6, 0x45b517d6, 0x45b517d6, 0x754cbd1b, 0x9cc603a8},
          "interceptions precede the unit loss and blast reports");
    f.grants.types[0].wmd_capable = false;
    f.defenders.clear();
    const auto plot = f.arena.View(f.dest->index);
    check(world.WMDStrikeInto(&f.a.unit, &plot, weapon) && !f.a.move.attacks_remaining,
          "unit plot overload resolves even an incapable launcher");
    f.a.move.domain = 1;
    check(world.WMDStrikeInto(&f.a.unit, to.x, to.y, weapon) && f.gameplay.calls == 603,
          "coordinate overload selects air combat for aircraft");
}

void air_payloads() {
    AirFixture f;
    auto& w = f.combat_world;
    auto& a = f.a.actor;
    GameCore::Combat::Results r{&a, &f.d.actor, nullptr, to, Type::air};
    r.wmd = 7;
    check(r.wmd_status == WMDStatus::none && !w.CanDeployWMD(nullptr, 0, &r) &&
          r.wmd_status == WMDStatus::no_attacker, "absent deployment source");
    check(!w.CanUseWMD(a, &r) && r.wmd_status == WMDStatus::incapable &&
          !w.CanDeployWMD(&a, 0, nullptr), "missing capability");
    f.a.move.bombard_combat = 30;
    f.tile.owner = barbarian;
    f.tile.improvement = 0;
    f.cities.plots.at(f.dest->index).improvement_owner = barbarian;
    check(w.GenerateAirUnitVsLocationCombatResults(r, nullptr) &&
          r.wmd_status == WMDStatus::incapable && !r.location_pillaged,
          "rejection leaves a valid location result and skips ordinary pillage");
    w.ResolveAirUnitVsLocationCombat(r);
    check(!f.tile.pillaged && f.awards.empty(), "rejection dispatches neither payload effect");
    f.grants.abilities = {{}, {.hash = 0x14a05859}};
    f.a.unit.veteran.abilities = {1, 0};
    check(!w.CanUseWMD(a, nullptr), "inactive matching ability");
    f.a.unit.veteran.abilities[1] = 1;
    check(w.CanUseWMD(a, &r) && r.wmd_status == WMDStatus::incapable,
          "ability grants capability without overwriting status");
    f.a.unit.veteran.abilities.clear();
    f.grants.types[0].wmd_capable = true;
    f.a.unit.health.damage = 40;
    check(w.CanUseWMD(a, nullptr) && w.CanDeployWMD(&a, 10, &r) &&
          r.wmd_status == WMDStatus::deployed && !w.CanDeployWMD(&a, 11, &r) &&
          r.wmd_status == WMDStatus::intercepted, "definition capability and inclusive health threshold");
    f.a.unit.health.SetAdvancedPillaging(true);
    check(w.CanDeployWMD(&a, 59, nullptr) && !w.CanDeployWMD(&a, 60, &r) &&
          r.wmd_status == WMDStatus::intercepted, "advanced threshold includes existing damage");

    f.a.unit.health.damage = 0;
    f.a.unit.health.SetAdvancedPillaging(false);
    r.SetUnit(Slot::interceptor, &f.i.actor);
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    check(w.GenerateAirCombatResults(&r, &f.gameplay) && r.wmd_status == WMDStatus::intercepted &&
          !r.location_pillaged && r.attack.damage_to == 54 && r.interceptor.hit.damage_to == 26 &&
          !r.defense.damage_to && r.attack.xp == 4 && r.defense.xp && !r.anti_air.hit.xp &&
          f.gameplay.calls == 604 && f.gameplay.seed == 0x85de4f29,
          "payload overrides unit target, tests after three support draws and uses location XP slots");
    Arsenal stock{f, 2};
    r.SetWMDType(stock.type);
    auto spent = f.game.GetSignals().wmd_count_changed.Subscribe([&](const auto*, int type, int delta) {
        check(type == 0 && delta == -1 && f.a.unit.health.damage == 54 &&
              f.i.unit.health.damage == 26 && f.awards.size() == 1 && !f.a.xp.points,
              "interception changes inventory between support and attacker XP");
    });
    f.config.game_mode = 0x0c67cee3;
    w.ResolveAirCombat(r);
    check(stock.inventory.GetWeaponCount(stock.type) == 1 && !f.tile.pillaged && !f.d.unit.health.damage && !f.d.xp.points &&
          f.a.xp.points == 4 && f.awards.size() == 1 && f.a.move.remaining_q8 == 512 &&
          std::ranges::count(f.stages, Stage::multiplayer_notice) == 0,
          "location resolution ignores primary unit even in multiplayer");

    AirFixture g;
    auto& world = g.combat_world;
    g.grants.types[0].wmd_capable = true;
    GameCore::Combat::Results strike{&g.a.actor, nullptr, &g.district, to, Type::air};
    strike.wmd = 8;
    strike.SetUnit(Slot::interceptor, &g.i.actor);
    GameEffects::CombatProposals proposals;
    bool proposed = false, forgotten = false;
    proposals.proposed = [&](Hash, GameEffects::ProposedCombat& proposal) {
        check(proposal.type == Combat::CombatType::melee && proposal.attacker == &g.a.unit.health &&
              proposal.defender == &g.i.unit.health && proposal.plot == g.dest, "live support proposal");
        proposed = true;
        proposal.attack = proposal.defense = 2;
    };
    proposals.destroyed = [&](Hash, auto&) {
        check(proposed && strike.interceptor.hit.damage_to == 30 && !strike.attack.damage_to,
              "forget after interceptor hit and before final attacker damage");
        forgotten = true;
    };
    world.proposals = &proposals;
    check(world.GenerateAirCombatResults(&strike, nullptr) && strike.wmd_status == WMDStatus::deployed &&
          strike.attack.damage_to == 30 && !strike.defense.damage_to && !strike.defense.outer &&
          forgotten && strike.attack.GetStrengthModifier() == 2 && strike.interceptor.hit.GetStrengthModifier() == 2,
          "payload also overrides district");
    bool detonated = false;
    Arsenal bomber{g, 1};
    strike.SetWMDType(bomber.type);
    auto blast = g.game.GetSignals().nuke_used.Subscribe([&](Id player, PlotCoord p, Id type) {
        check(player == 0 && type == 0 && p == to && g.i.unit.health.damage == 30 &&
              g.a.unit.health.damage == 30 && !g.a.xp.points, "deployment after support");
        detonated = true;
    });
    world.ResolveAirUnitVsLocationCombat(strike);
    check(detonated && g.a.xp.points == 4 && g.awards.size() == 1 && g.damage_types.empty() &&
          g.gameplay.calls == 601, "detonation after support without extra draw");
}

void air_locations() {
    AirFixture f;
    auto& w = f.combat_world;
    f.defenders.clear();
    f.tile.owner = barbarian;
    f.tile.improvement = 0;
    f.cities.plots.at(f.dest->index).improvement_owner = barbarian;
    f.a.move.bombard_combat = 30;
    GameCore::Combat::Results r{&f.a.actor, nullptr, nullptr, to, Type::air};
    r.SetUnit(Slot::interceptor, &f.i.actor);
    r.SetUnit(Slot::anti_air, &f.aa.actor);
    w.GenerateAirUnitVsLocationCombatResults(r, nullptr);
    check(!r.location_pillaged && r.attack.damage_to == 60 && r.interceptor.hit.damage_to == 30 &&
          r.attack.xp == 4 && r.defense.xp != 0 && !r.anti_air.hit.xp, "support blocks normal pillage");
    f.a.unit.health.SetAdvancedPillaging(true);
    w.GenerateAirUnitVsLocationCombatResults(r, nullptr);
    check(r.location_pillaged, "advanced pillage after support");
    std::vector<std::pair<Id, Id>> buildings;
    f.pillage.on_pillage = [&](auto& unit, Id imp, Id b, Id d, Id index) {
        check(&unit == &f.a.unit && index == f.dest->index && f.score.tiles_pillaged == 1,
              "signal after improvement stats");
        if (imp == -1) buildings.emplace_back(b, d);
    };
    w.ResolveAirUnitVsLocationCombat(r);
    check(f.tile.pillaged && f.a.unit.health.damage == 60 && f.i.unit.health.damage == 30 &&
          f.a.xp.points == 4 && f.score.tiles_pillaged == 1 && f.awards.size() == 2,
          "improvement pillage without plunder");
    f.tile.improvement = -1;
    f.tile.city_id = 9;
    auto& city = f.cities.players[barbarian].cities.try_emplace(9, WorkerCityID{barbarian, 9},
                   f.grants.State(barbarian).religion).first->second;
    f.target.district = Site{barbarian, 0, false, false, false, true};
    f.target.district_type = 0;
    PlotYield::DistrictState state{0, true};
    f.tile.district = &state;
    ZoningDefinition def{};
    GameCore::Player::Districts player{{&def, 1}, {20}};
    DistrictWork work{state, f.dest->index, 20};
    GameCore::City::Districts districts{player, f.tiles, {&work}};
    city.queue.effects.districts = &districts;
    city.queue.buildings_q8.resize(1);
    city.queue.districts_q8.resize(1);
    city.queue.zoning_plots = {-1};
    city.buildings.entries.resize(1);
    city.buildings.SetBuildingLocation(0, f.dest->index);
    f.pillage.first_pillagable_building = [&](const auto&, const auto&) {
        return city.buildings.IsPillaged(0) ? -1 : 0;
    };
    f.pillage.production_cost = [](const auto&, Id) { return 20; };
    GameCore::Combat::Results location{&f.a.actor, nullptr, nullptr, to, Type::air};
    check(w.GenerateAirCombatResults(&location, &f.gameplay) && location.location_pillaged,
          "district location generation");
    w.ResolveAirCombat(location);
    w.ResolveAirCombat(location);
    w.ResolveAirCombat(location);
    check(buildings == std::vector<std::pair<Id, Id>>{{0, -1}, {-1, 0}} && state.pillaged &&
          city.queue.buildings_q8[0] == 15 * 256 && city.queue.districts_q8[0] == 15 * 256 &&
          f.gameplay.calls == 601, "building before district, no duplicate signal or random draw");
    AirFixture g;
    g.defenders.clear();
    g.a.move.bombard_combat = 30;
    g.tile.owner = barbarian;
    g.tile.improvement = 0;
    g.cities.plots.at(g.dest->index).improvement_owner = barbarian;
    g.nearby = {&g.i.move, &g.aa.move};
    check(g.combat_world.TestAirAttackInto(g.a.actor, to) &&
          g.combat_world.AirAttackInto(g.a.actor, to) && !g.tile.pillaged &&
          g.a.unit.health.damage == 54 && g.gameplay.seed == 0x85de4f29 &&
          g.gameplay.calls == 604 && !g.a.move.attacks_remaining && !g.score.tiles_pillaged,
          "successful execution consumes attack even when support blocks pillage");
}

void globalEvents() {
    using GameCore::Context::Globals;
    auto* previous = Globals::GetContext();
    auto* previousGame = Globals::GetGame();
    Fixture f;
    Test::DefinitionContext context(f.game);
    auto& repo = context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::Instance active;
    Globals::ms_pkCurrentGame = &active;
    auto& ai = context.global_ai;
    active.global_ai = &ai;
    auto& signals = f.game.GetSignals();
    auto& slot = f.config.slots[0];
    slot.level = Religion::minor_level;
    f.config.slots[barbarian].level = Initialization::barbarian;
    for (int id : {0, barbarian}) {
        f.game.players[id].game = &f.game;
        f.game.players[id].id = id;
    }
    const auto calls = f.gameplay.GetCallCount();
    const auto seed = f.gameplay.GetSeed();
    auto speed = std::make_unique<GameCore::Definition::GameSpeed>();
    speed->hash = f.config.GetGameSpeedType();
    speed->cost_multiplier = 150;
    const_cast<GameCore::Definition::GameSpeedCollection&>(repo->GetGameSpeedDefinitions()).push_back(std::move(speed));
    auto agenda = std::make_unique<GameCore::Definition::Agenda>();
    agenda->SetAgendaType("AGENDA_STARTUP");
    agenda->SetCollectionIndex(0);
    const auto hash = agenda->GetTypeHash();
    const_cast<GameCore::Definition::AgendaCollection&>(repo->GetAgendaDefinitions()).push_back(std::move(agenda));
    for (auto missing : {0u, UINT32_MAX, hash + 1}) {
        slot.agenda = missing;
        check(int(ai.GetHistoricalAgenda(&f.game.players[0])) == -1, "unknown agenda");
    }
    slot.agenda = f.config.slots[barbarian].agenda = hash;
    check(int(ai.GetHistoricalAgenda(&f.game.players[0])) == 0 &&
          int(ai.GetHistoricalAgenda(&f.game.players[barbarian])) == -1, "configured agenda and barbarian exclusion");
    Initialization::AgendaRules rules;
    rules.agendas.resize(1);
    f.game.agenda_rules = &rules;
    f.game.lists.majors = {0};
    slot.level = Initialization::major;
    f.game.InitializePlayerHistoricalAgendas();
    check(f.game.players[0].GetAgendas().at(0) == 0 && f.game.players[0].agenda_visibility.at(0) == 0,
          "historical agenda applied from active catalog");
    check(ai.m_syncArchive.variables.size() == 8 && ai.GetDefaultAiDiscount() == FixedPointT<8>{2} &&
          !ai.IsInitialized() && !ai.IsProcessingAi(), "global construction");
    GameCore::AI::Operation::OperationEvaluator::StartupGame();
    ai.ProcessAi();
    ai.Initialize();
    ai.Initialize();
    check(ai.GetDefaultAiDiscount().GetRaw() == 341 && ai.m_valueHorizons == std::vector<int>{75, 150, 300, 50},
          "inverse discount and three scaled horizons");
    auto total = [&] { return ai.GetMayhemTracker().GetMayhem(); };
    signals.building_pillage_changed.Emit(nullptr, 0, false);
    check(!ai.IsProcessingAi() && total() == 0, "startup and building repair");
    signals.building_pillage_changed.Emit(nullptr, 0, true);
    signals.district_pillaged.Emit(nullptr);
    signals.improvement_pillaged.Emit(nullptr, 0);
    check(total() == 5, "district uses building weight");
    signals.unit_wmd_strike.Emit(nullptr, nullptr, 0);
    signals.player_denounced.Emit(&f.game.players[0], &f.game.players[barbarian]);
    signals.player_destroyed.Emit(barbarian);
    signals.war_declared.Emit(0, barbarian, 0, false);
    check(total() == 11, "launch and denouncement, barbarian exclusions");
    GameCore::Combat::Results result{&f.a.actor, &f.d.actor};
    signals.combat_occurred.Emit(result);
    check(total() == 11.5f, "barbarian combat");
    f.d.unit.health.damage = f.d.unit.health.max_damage;
    signals.combat_occurred.Emit(result);
    check(total() == 12.5f, "barbarian death");
    result.SetUnit(Slot::attacker, nullptr);
    result.SetDistrict(Slot::attacker, &f.district);
    signals.combat_occurred.Emit(result);
    check(total() == 14, "district killing a barbarian uses the full unit death weight");
    f.config.slots[barbarian].level = Religion::minor_level;
    signals.player_destroyed.Emit(barbarian);
    signals.war_declared.Emit(0, barbarian, 0x73b8c966, true);
    signals.war_declared.Emit(0, barbarian, 0x4396d725, false);
    signals.war_declared.Emit(0, barbarian, 0, false);
    check(total() == 24, "destruction and half, double, standard declarations");
    ai.Uninitialize();
    signals.building_pillage_changed.Emit(nullptr, 0, true);
    check(total() == 24 && signals.player_introduced.Empty(), "global event teardown");
    ai.Initialize();
    signals.district_pillaged.Emit(nullptr);
    check(total() == 2 && seed == f.gameplay.GetSeed() && calls == f.gameplay.GetCallCount(),
          "restart resets mayhem and subscribes once without random draws");
    ai.Uninitialize();
    Globals::ms_pkCurrentGame = previousGame;
    Globals::ms_pkCurrentContext = previous;
}
} // namespace
int main() {
    const PromotionClasses classes{{9, 11}};
    check(classes.size() == 2 && classes.GetCount() == 2 && classes.At(1) == &classes.hashes[1] &&
          !classes.At(2) && !classes.At(UINT32_MAX) && !PromotionClasses{}.GetCount(), "promotion class rows");
    try {
        globalEvents();
        registration();
        actor_fields();
        legality();
        priority_rules();
        targeting();
        experience();
        generation();
        member_bindings();
        versus_type();
        dispatch();
        resolution();
        district_modifiers();
        districts();
        {
            auto* previous = GameCore::Context::Globals::GetContext();
            Test::DefinitionContext definitions;
            definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
            tactical_priorities();
            tactical_assignment(&definitions.global_ai);
            tactical_assignment();
            tactical_assignment(nullptr, true);
            attack_targets();
            operation_units(AttackMode::nearby);
            operation_units(AttackMode::nearTarget);
            operation_units(AttackMode::march);
            operation_units(AttackMode::unrestricted);
            operation_district(false);
            {
                Test::BehaviorTreeGame active(&definitions.global_ai);
                definitions.global_ai.Initialize();
                Test::AssaultRules rules;
                GameCore::AI::BehaviorTree::Factory::Edit().Initialize();
                operation_district(true);
            }
            operation_siege();
            camp_defense();
            camp_ranged(false);
            camp_ranged(true);
            GameCore::Context::Globals::ms_pkCurrentContext = previous;
        }
        {
            auto* previous = GameCore::Context::Globals::GetContext();
            Test::DefinitionContext definitions;
            definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
            Test::BehaviorTreeGame active(&definitions.global_ai);
            definitions.global_ai.Initialize();
            Test::CampAttackRules rows(true);
            GameCore::AI::BehaviorTree::BehaviorTree::InitializeUpdateFunctions();
            GameCore::AI::BehaviorTree::Factory::Edit().Initialize();
            naval_superiority();
            operation_district(false, true);
            GameCore::Context::Globals::ms_pkCurrentContext = previous;
        }
        update();
        priority_eligibility();
        priority_targets();
        priority_start();
        priority_resolution();
        game_statistics();
        archive();
        all_members();
        district_strike();
        war_targets();
        era_anti_air();
        air_orders();
        air_targets();
        air_support();
        death_notification();
        interceptor_loss();
        attacker_interception_loss();
        nonfatal_interception();
        attacker_anti_air_loss();
        nonfatal_anti_air();
        air_support_resolution();
        unit_proposals();
        air_units();
        air_districts();
        air_locations();
        blast_infrastructure();
        blast_espionage();
        blast_war();
        blast_population();
        strike_orders();
        icbm_deployments();
        icbm();
        air_payloads();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
