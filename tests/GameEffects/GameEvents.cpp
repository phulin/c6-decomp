#include "GameEffects/ObjectPoolComparer.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/GameEvents.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "EffectOwnerFixture.hpp"
#include "VillageRules.hpp"
#include "HealingFixture.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/UnitGoodyHutReference.hpp"



#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Modifiers;

struct Token : GameEffects::Objects::ModifierObject {
    Token(Id key, bool temp = false) : GameEffects::Objects::ModifierObject(0), key(key) { temporary = temp; }
    bool Equal(const GameEffects::Objects::ModifierObject& other) const override {
        return key == static_cast<const Token&>(other).key;
    }
    Id key;
};

void pool() {
    const std::tuple<int, std::weak_ptr<GameEffects::IModifierObject>> entry{-2, {}};
    const ObjectPoolComparer less;
    check(less(entry, 0) && less(-3, entry) && !less(entry, -2) && !less(-2, entry) &&
          !less(entry, -3) && !less(0, entry), "signed pool key independent of ownership");
    GameEffects::ObjectPool pool;
    check(pool.GetNextInstanceId() == 1 && pool.GetObjects().empty(), "empty pool");
    auto first = pool.Share(std::make_shared<Token>(1));
    auto second = pool.Share(std::make_shared<Token>(2));
    auto temp = pool.Share(std::make_shared<Token>(1, true));
    check(first->GetInstanceId() == 1 && second->GetInstanceId() == 2 && temp->GetInstanceId() == -1 &&
          pool.GetNextInstanceId() == 3 && pool.GetObjects().size() == 2, "separate numbering");
    check(pool.Share(std::make_shared<Token>(1)) == first && pool.Share(std::make_shared<Token>(1, true)) == temp &&
          pool.FindObject(-1) == temp && pool.FindObject(2) == second && !pool.FindObject(0), "canonical handles");
    first.reset();
    temp.reset();
    check(!pool.FindObject(1) && !pool.FindObject(-1) && pool.GetObjects().size() == 2, "weak storage");
    pool.Trim();
    check(pool.GetObjects().size() == 1 && pool.GetObjects()[0].second.lock() == second, "trim both indexes");
    pool.SetNextInstanceId(21);
    auto third = std::make_shared<Token>(2);
    pool.Append(third);
    check(pool.FindObject(21) == third && !pool.FindObject(20) && pool.GetNextInstanceId() == 22 &&
          pool.Share(std::make_shared<Token>(2)) == second, "append bypasses sharing");
    pool.ClearObjects();
    check(pool.GetObjects().empty() && !pool.FindObject(2) && !pool.FindObject(21) &&
          pool.GetNextInstanceId() == 22 && pool.Share(std::make_shared<Token>(2)) != second &&
          pool.Share(std::make_shared<Token>(1, true))->GetInstanceId() == -2, "clear preserves counters");
}

void movement_signals() {
    GameEventHandler::Movement moved;
    GameCore::Unit::Instance a{4, 1, 27}, b{4, 1, 28}, c{1, 1, 27};
    std::string trace;
    {
        GameEventHandler events;
        events.BindMovement(moved);
        events.Listen([&] { trace += moved.Empty() ? 'X' : '!'; });
        events.Listen([&] { trace += 'Y'; });
        auto off = events.WhenUnitMoves(UnitLifetime::GetComponentID(a),
            [&](const auto& unit, PlotCoord from, PlotCoord to) {
                check(&unit == &a && from == PlotCoord{2, 3} && to == PlotCoord{4, 5}, "movement data");
                trace += 'U';
            });
        events.WhenPlayerUnitMoves(4, [&](const auto& unit, PlotCoord, PlotCoord) {
            trace += &unit == &a ? 'A' : 'B';
        });
        moved.Emit(a, {2, 3}, {4, 5});
        moved.Emit(b, {}, {});
        moved.Emit(c, {}, {});
        off();
        moved.Emit(a, {}, {});
        check(trace == "UABA", "unit then owner, independent cancellation");
    }
    check(trace == "UABAXY" && moved.Empty(), "disconnect subscriptions on destruction");
}

struct HookFixture : OwnerFixture {
    std::string trace;
    GameEffects::Instance instance{objects.pool};
    GameEffects::ModifierSystem& system = instance.GetModifierSystem();
    EventRules rules{objects, system};
    Collections::Roster roster{};
    Requirements::CitySignals signals;
    GameEventHandler events;

    HookFixture() {
        auto collection = std::make_shared<CollectionFactory>();
        collection->create = [](const Object& target) {
            auto owner = std::make_shared<GameEffects::Collections::Owner>();
            owner->Initialize(target);
            return owner;
        };
        auto effect = std::make_shared<EffectFactory>();
        effect->create = [this](const Definition& def, const Object&) {
            Effect e;
            e.apply = [this, def](const Object&, Id) {
                trace += def->id;
                return true;
            };
            e.remove = [](const Object&, Id) { return true; };
            return e;
        };
        system.GetLibrary().factories[12] =
            std::make_shared<GameEffects::Factories::DynamicModifierFactory>(Resolve{}, collection, effect);
        for (auto name : {"A", "B", "C", "D", "E", "F", "G"}) {
            auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
            def->id = name;
            def->type = name[0] == 'B' ? 99 : 12;
            system.AddModifierDefinition(def);
        }
    }

    std::size_t count(const Object& obj) { return system.GetModifiersOwnedBy(obj).size(); }
};

void alliances() {
    HookFixture f;
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy players[2];
    for (Id i = 0; i < 2; ++i) {
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    relations.level_two = 10;
    relations.level_three = 20;
    const Collections::AllianceReference ref{0, 1, 4};
    auto owner = ev::MakeObject(f.objects, ref);
    AllianceEffects effects{f.system, relations, f.objects,
        {{4, 2, "C"}, {3, 1, "D"}, {4, 1, "B"}, {4, 1, "A"}, {4, 3, "G"}}};
    owner->GetOnDestroyed().Subscribe([&](const Object& object) {
        check(object == owner && !f.count(owner), "cleared alliance before destruction signal");
        f.trace += '-';
    });
    auto& e = f.events;
    for (auto key : {Collections::AllianceReference{-1, 1, 4}, {0, -1, 4}, {0, 1, -1}}) {
        e.OnAllianceStarted_AttachGameEffects(effects, key);
        e.OnAllianceEnded_DetachGameEffects(effects, key);
    }
    e.OnAllianceStarted_AttachGameEffects(effects, {0, 1, 6});
    e.OnAllianceLeveled_ReapplyGameEffects(effects, 0, 1, 2);
    check(f.trace.empty(), "invalid, absent or empty alliance");
    e.OnAllianceStarted_AttachGameEffects(effects, ref);
    check(f.trace == "A" && f.count(owner) == 1, "level one selection");
    e.OnAllianceEnded_DetachGameEffects(effects, ref);
    check(f.trace == "A-", "direct end");
    f.trace.clear();
    relations.effects.signal = [&](auto signal, Id first, Id second, Id value) {
        e.OnRelationSignal(effects, signal, first, second, value);
    };
    relations.SetIsAllied(0, 1, 4, 1);
    players[0].ChangeAlliancePointsWithPlayer(1, 10);
    e.OnAllianceLeveled_ReapplyGameEffects(effects, 0, 1, 3);
    check(f.trace == "A-AC" && f.count(owner) == 2, "live level, cumulative ordered reattachment");
    relations.points_multiplier = 10;
    relations.friendship_limit = 30;
    const Id living[] = {0, 1};
    relations.DoTurn(2, living);
    relations.SetIsAllied(0, 1, -1, 2);
    check(f.trace == "A-AC-ACG-" && !f.count(owner) && !f.gameplay.calls, "signal teardown");
}

void initialization_hooks() {
    HookFixture f;
    auto& player = f.game.players[0];
    auto& e = f.events;
    auto& rules = f.rules;
    rules.traits = {{11, {}, "C"}, {{}, 15, "A"}, {12, 15, "B"}, {13, {}, "G"}};
    e.OnPlayerInitialized_AttachGameEffects(rules, nullptr);
    e.OnPlayerInitialized_AttachGameEffects(rules, &player);
    e.OnGameStarted_AttachGameEffects(rules);
    check(f.trace.empty() && !player.GetModifierObject(), "unused player or empty game");
    player.ever_alive = true;
    e.OnPlayerInitialized_AttachGameEffects(rules, &player);
    check(f.trace.empty() && player.GetModifierObject(), "missing definitions still materialize owner");
    f.config.leaders = {{11, 0}, {12, 1}, {13, 2}};
    f.config.civilizations = {{15, 0}};
    f.config.slots[0].leader = 1;
    f.config.slots[0].civilization = 15;
    rules.inherit_from = {{12, 11}, {11, 12}};
    e.BindPlayerInitialization(rules, f.roster);
    f.roster.player_initialized.Emit({{}, 0});
    check(f.trace == "AC" && f.count(player.GetModifierObject()) == 2, "inherited and civilization traits");
    f.config.slots[0].level = init::barbarian;
    f.config.slots[0].civilization = init::none;
    rules.barbarian_leader = 13;
    e.OnPlayerInitialized_AttachGameEffects(rules, &player);
    check(f.trace == "ACG", "barbarian leader override");
    auto game = ev::MakeGameObject(f.objects, 0, 0);
    rules.game = {"F", "D"};
    e.OnGameStarted_AttachGameEffects(rules);
    check(f.trace == "ACGDF" && f.count(game) == 2 && !f.gameplay.calls, "game definitions");
}

void annexation() {
    HookFixture f;
    auto& e = f.events;
    auto& rules = f.rules;
    e.OnPlotAnnexed_ReapplyGameEffects(rules, f.p, f.key);
    check(f.objects.pool.GetNextInstanceId() == 1, "bare plot ignored");
    f.tile.improvement = 0;
    f.objects.rules[{ev::Source::improvement, 0}] = {42, {"C", "A"}};
    auto old = f.objects.pool.Share(std::make_shared<GameEffects::Objects::Improvement>(f.objects,
        GameEffects::ImprovementReference{f.cities, &f.p, 0}));
    old->GetOnDestroyed().Subscribe([&](const Object&) { f.trace += '-'; });
    f.cities.plots.at(f.p.index).purchased = WorkerCityID{1, 25};
    e.OnPlotAnnexed_ReapplyGameEffects(rules, f.p, f.key);
    check(f.trace == "-" && f.objects.pool.GetNextInstanceId() == 2, "remove before missing definition");
    f.defs.improvements.push_back({42});
    e.BindAnnexation(rules, f.signals);
    f.signals.plot_annexed.Emit(1, nullptr, &f.p, f.key);
    const auto current = f.objects.pool.Share(std::make_shared<GameEffects::Objects::Improvement>(f.objects,
        GameEffects::ImprovementReference{f.cities, &f.p, 0}));
    check(f.trace == "--AC" && f.count(current) == 2 && !f.count(old), "old city then live improvement");
    f.objects.rules.clear();
    f.cities.plots.at(f.p.index).purchased = f.key;
    e.OnPlotAnnexed_ReapplyGameEffects(rules, f.p, {1, 25});
    check(!f.count(current) && !f.count(old) && !f.gameplay.calls, "empty query still clears previous effects");
}

void activation() {
    HookFixture f;
    GameCore::Game::GreatPeople people;
    people.individuals = {{0, 0}};
    Relics::Rules rules;
    Relics::Culture culture{f.gameplay, rules, 31};
    GreatPeople::GreatActivation state{people, f.cities, culture};
    state.actions.resize(1);
    const ZoningDefinition definitions[1]{};
    const Id replacements[] = {f.state.type};
    GameCore::Player::Districts districts{definitions, {}};
    districts.build_districts = replacements;
    state.districts[0] = &districts;
    state.actions[0].district = 0;
    state.wonder_district = f.state.type;
    state.sites[f.p.index].district = &f.district;
    auto& unit = f.unit;
    unit.operations.location = f.p.location;
    auto& units = f.grants.occupants;
    units.AddUnit({GameCore::PlayerTypes(0), unit.id, GameCore::Player::ComponentID::UNIT}, f.p.location, 0, f.map);
    f.grants.State(0).movement.units[unit.id].combat = 0;
    f.game.players[1].id = 1;
    f.processor.players[1].valid = true;
    for (std::uint32_t id : {43, 44, 45, 46}) {
        auto& owner = f.grants.State(1);
        owner.units.try_emplace(id, 1, 1, id);
        auto& move = owner.movement.units[id];
        move.combat = 3;
        move.domain = id == 44 ? 1 : 2;
        units.AddUnit({GameCore::PlayerTypes(1), id, GameCore::Player::ComponentID::UNIT}, f.p.location, id == 43 ? 1 : 0, f.map);
    }
    using T = EventRules::Target;
    f.rules.actions = {{{0, T::player}, {"A"}}, {{0, T::district}, {"C"}}, {{0, T::wonder}, {"D"}},
                       {{0, T::unit}, {"E"}}, {{0, T::military}, {"F"}}, {{0, T::city}, {"G"}}};
    auto& e = f.events;
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, nullptr, 0);
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, &unit, -1);
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, &unit, 1);
    check(f.trace.empty() && !unit.GetModifierObject(), "invalid activation");
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, &unit, 0);
    auto& foreign = f.grants.State(1).units;
    check(f.trace == "ACDEFG" && f.count(f.objects.MakeObject(f.district.native)) == 2 &&
          f.count(unit.GetModifierObject()) == 1 && f.count(f.city.GetModifierObject()) == 1 &&
          f.count(f.game.players[0].GetModifierObject()) == 1 && f.count(foreign.at(45).GetModifierObject()) == 1 &&
          !foreign.at(43).GetModifierObject() && !foreign.at(44).GetModifierObject() &&
          !foreign.at(46).GetModifierObject(), "six targets and first combat unit on this layer");
    state.actions[0].district = 3;
    state.actions[0].military_domain = 1;
    state.sites[f.p.index].wonder_complete = true;
    f.cities.plots.at(f.p.index).purchased.reset();
    f.rules.actions.erase({0, T::player});
    f.rules.actions.erase({0, T::unit});
    e.BindActivation(f.rules, state);
    f.game.GetSignals().great_person_activated.Emit(&unit, 0);
    check(f.trace == "ACDEFGF" && f.count(foreign.at(44).GetModifierObject()) == 1 && !f.gameplay.calls,
          "completed wonder, wrong district, absent city and explicit military domain");
    state.actions[0].district = -1;
    state.actions[0].military_domain = 0;
    state.wonder_district = 6;
    state.sites[f.p.index].wonder_complete = false;
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, &unit, 0);
    f.game.map = nullptr;
    state.actions[0].military_domain = 2;
    e.OnGreatPersonActivated_AttachGameEffects(f.rules, state, &unit, 0);
    check(f.trace == "ACDEFGF", "unavailable district, wonder, military and map skip attachment");
}
void agenda() {
    HookFixture f;
    auto& e = f.events;
    auto& player = f.game.players[0];
    auto& rules = f.rules;
    rules.agenda_types[4] = "known";
    rules.agenda_traits["known"] = {"missing", "C", "B", "A"};
    e.OnPlayerAgendaAdded_AttachGameEffects(rules, nullptr, 4, 2);
    e.OnPlayerAgendaAdded_AttachGameEffects(rules, &player, 4, 2);
    check(!player.GetModifierObject() && f.trace.empty(), "agenda requires a player who was ever alive");
    player.ever_alive = true;
    e.OnPlayerAgendaAdded_AttachGameEffects(rules, &player, 3, 0);
    const auto owner = player.GetModifierObject();
    check(owner && f.trace.empty(), "missing agenda still creates the player owner");
    e.OnPlayerAgendaAdded_AttachGameEffects(rules, &player, 4, -3);
    check(f.trace == "AC" && f.count(owner) == 2, "ordered agenda trait join continues after failed modifier");
    for (const auto& modifier : f.system.GetModifiersOwnedBy(owner)) {
        const auto& def = modifier->GetDefinition();
        check(def->GetArguments() == ModifierArguments{{"ReasonVisibility", "-3"}} &&
              f.system.GetModifierDefinition(def->id)->GetArguments().empty(), "visibility is an instance override");
    }
    rules.agenda_traits[""] = {"D"};
    e.OnPlayerAgendaAdded_AttachGameEffects(rules, &player, -1, 6);
    check(f.trace == "ACD" && !f.gameplay.calls, "absent agenda uses the empty type");
}

void compliment() {
    HookFixture f;
    auto& e = f.events;
    auto& rules = f.rules;
    rules.moment_commemorations[5] = "moon";
    rules.compliments["moon"] = {"F", "A"};
    for (Id missing = 0; missing < 4; ++missing) {
        Id args[]{2, 5, 0, 1};
        args[missing] = -1;
        e.OnPrideMomentComplimented_AttachGameEffects(rules, args[0], args[1], args[2], args[3]);
    }
    e.OnPrideMomentComplimented_AttachGameEffects(rules, 2, 7, 0, 1);
    rules.moment_commemorations[7] = "unknown";
    e.OnPrideMomentComplimented_AttachGameEffects(rules, 2, 7, 0, 1);
    check(f.trace.empty() && !f.game.players[0].GetModifierObject(), "invalid compliment or no matching rows");
    e.OnPrideMomentComplimented_AttachGameEffects(rules, 2, 5, 0, 1);
    check(f.trace == "AF" && f.count(f.game.players[0].GetModifierObject()) == 2 &&
          !f.game.players[1].GetModifierObject() && !f.gameplay.calls, "compliment attaches to sender");
}

void works() {
    HookFixture f;
    auto& e = f.events;
    auto& rules = f.rules;
    rules.great_works[4] = {0xdeadbeef, {"C", "A"}};
    rules.great_works[2] = {31, {}};
    e.OnGreatWorkAdded_AttachGameEffects(rules, nullptr, 4);
    e.OnGreatWorkRemoved_DetachGameEffects(rules, nullptr, 4);
    for (Id type : {-1, 6}) {
        e.OnGreatWorkAdded_AttachGameEffects(rules, &f.city, type);
        e.OnGreatWorkRemoved_DetachGameEffects(rules, &f.city, type);
    }
    e.OnGreatWorkAdded_AttachGameEffects(rules, &f.city, 2);
    check(f.objects.pool.GetNextInstanceId() == 1, "invalid or empty work creates no owner on addition");
    e.OnGreatWorkAdded_AttachGameEffects(rules, &f.city, 4);
    const auto owner = f.objects.MakeObject(&f.city, 2, 0xdeadbeef);
    check(f.trace == "AC" && f.count(owner) == 2 && !f.count(f.city.GetModifierObject()), "work uses city subtype and hash");
    owner->GetOnDestroyed().Subscribe([&](const Object&) { f.trace += '-'; });
    e.OnGreatWorkRemoved_DetachGameEffects(rules, &f.city, 2);
    check(f.trace == "AC" && f.count(owner) == 2, "unrelated work remains attached");
    rules.great_works[4].modifiers.clear();
    e.OnGreatWorkRemoved_DetachGameEffects(rules, &f.city, 4);
    check(f.trace == "AC-" && !f.count(owner) && !f.gameplay.calls, "empty query still destroys work owner");
}

void village_references() {
    using GameCore::GoodyHutTypes;
    using GameEffects::UnitGoodyHutReference;
    using GameEffects::PlotGoodyHutReference;
    OwnerFixture f;
    GameCore::Unit::Instance second{0, 3, 43};
    const GoodyHutTypes a{1}, b{2};
    auto unit = UnitGoodyHutReference::Create(&f.unit, a);
    auto next = UnitGoodyHutReference::Create(&second, b);
    check(UnitGoodyHutReference{} == UnitGoodyHutReference(nullptr, GoodyHutTypes{-1}) &&
          UnitGoodyHutReference{} < unit && unit == UnitGoodyHutReference(&f.unit, a) && unit != next &&
          unit < next && !(next < unit) && !(unit < UnitGoodyHutReference(&f.unit, b)) &&
          !(unit < UnitGoodyHutReference(&second, a)), "unit identity and strict component and subtype comparisons");
    auto& world = f.mapInstance;
    const auto* first = world.BorrowPlot(0);
    const auto* last = world.BorrowPlot(1);
    auto plot = PlotGoodyHutReference::Create(first, a);
    auto other = PlotGoodyHutReference::Create(last, b);
    check(PlotGoodyHutReference{} == PlotGoodyHutReference(nullptr, GoodyHutTypes{-1}) &&
          PlotGoodyHutReference{} < plot && plot == PlotGoodyHutReference(first, a) && plot != other &&
          plot < other && !(other < plot) && !(plot < PlotGoodyHutReference(first, b)) &&
          !(plot < PlotGoodyHutReference(last, a)), "plot identity and strict index and subtype comparisons");
}

void registration() {
    using GameCore::GoodyHutTypes;
    Test::VillageRules catalog;
    HookFixture f;
    auto gold = std::make_unique<GameCore::Definition::Yield>();
    gold->SetYieldType("YIELD_GOLD");
    gold->SetCollectionIndex(f.defs.types.gold);
    const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions()).push_back(std::move(gold));
    auto& world = f.mapInstance;
    f.game.map_instance = &world;
    f.game.grants = &f.grants;
    f.game.players[0].game = &f.game;
    f.game.player_to_id[0] = f.game.player_to_index[0] = 0;
    f.unit.roster = &f.grants;
    f.tile.city_id = f.key.id;
    f.yields.cities.push_back({f.key, f.p.index, &f.city.buildings});
    const auto* site = world.BorrowPlot(f.p.index);
    auto& s = f.game.GetSignals();
    auto& player = f.game.players[0];
    player.ever_alive = true;
    f.processor.players[1].valid = true;
    f.game.players[1].id = 1;
    GameEventHandler::Movement moved;
    GameCore::Game::GreatPeople people;
    people.individuals = {{0, 0}};
    Relics::Rules rules;
    Relics::Culture culture{f.gameplay, rules, 31};
    GreatPeople::GreatActivation activation{people, f.cities, culture};
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy players[2];
    for (Id i = 0; i < 2; ++i) {
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    auto game = ev::MakeGameObject(f.objects, 0, 0);
    auto commemoration = f.objects.MakeObject(&player, 5, 42);
    auto alliance = ev::MakeObject(f.objects, Collections::AllianceReference{0, 1, 4});
    AllianceEffects effects{f.system, relations, f.objects, {{4, 1, "A"}}};
    const Quests::CommemorationDefinition rows[]{{42, {"G"}}};
    Quests::CommemorationEffects commemorations{f.system, rows, [&](Id id, Id subtype, Id hash) {
        return f.objects.MakeObject(f.game.EditValidPlayer(id), subtype, hash);
    }};
    auto subscriptions = [&](bool active) {
        auto check_all = [active](const auto&... signals) {
            check(((signals.Empty() != active) && ...), "effect subscription lifetime");
        };
        check_all(moved, s.belief_added_to_religion, s.belief_added_to_pantheon, s.building_constructed,
            s.building_destroyed, s.building_pillage_changed, s.project_completed, s.civic_culturevated,
            s.improvement_constructed, s.improvement_destroyed, s.improvement_pillaged, s.improvement_repaired,
            s.city_destroyed, s.district_constructed, s.district_destroyed, s.district_pillaged, s.district_repaired,
            f.roster.player_initialized, s.player_agenda_added, s.policy_enacted, s.policy_retracted, s.policy_obsoleted,
            s.game_started, s.government_enacted, s.government_retracted, s.tech_researched, s.unit_destroyed,
            s.unit_ability_earned, s.unit_ability_revoked, s.unit_promotion_earned, s.unit_promotion_revoked,
            s.unit_hut_effect, s.plot_hut_effect, s.great_person_created, s.great_person_activated,
            s.governor_established_effect, s.governor_removed_effect, s.governor_promoted_effect,
            relations.effects.alliance_declared, relations.effects.alliance_ended, relations.effects.alliance_leveled,
            s.commemoration_begun, s.commemoration_ended, s.pride_moment_complimented, f.signals.plot_annexed,
            s.great_work_added, s.great_work_removed);
    };
    f.config.world_builder = true;
    {
        ev::GameplayEvents handler{f.rules, moved, f.roster, f.signals, activation, effects, commemorations};
        subscriptions(false);
    }
    f.config.world_builder = false;
    {
        ev::GameplayEvents handler{f.rules, moved, f.roster, f.signals, activation, effects, commemorations};
        subscriptions(true);
        handler.WhenPlayerUnitMoves(0, [&](const auto&, PlotCoord, PlotCoord) { f.trace += 'M'; });
        moved.Emit(f.unit, {}, {});
        f.rules.game = {"D"};
        s.game_started.Emit();
        f.rules.agenda_types[1] = "agenda";
        f.rules.agenda_traits["agenda"] = {"C"};
        s.player_agenda_added.Emit(&player, 1, 2);
        f.rules.moment_commemorations[4] = "age";
        f.rules.compliments["age"] = {"E"};
        s.pride_moment_complimented.Emit(3, 4, 0, 1);
        f.rules.great_works[0] = {22, {"F"}};
        s.great_work_added.Emit(&f.city, 0);
        auto work = f.objects.MakeObject(&f.city, 2, 22);
        check(f.trace == "MDCEF" && f.count(work) == 1, "movement, startup, agenda, compliment and work dispatch");
        s.great_work_removed.Emit(&f.city, 0);
        f.objects.rules[{ev::Source::policy, 1}] = {88, {"A"}};
        s.policy_enacted.Emit(&player, 1);
        const auto policy = f.objects.MakePolicy(&player, 1);
        check(!f.count(work) && f.count(policy) == 1, "work removal and policy enactment");
        s.policy_obsoleted.Emit(&player, 1);
        f.objects.rules[{ev::Source::technology, 4}] = {44, {"D"}};
        s.tech_researched.Emit(0, 4);
        f.objects.rules[{ev::Source::belief, 5}] = {33, {"E"}};
        s.belief_added_to_religion.Emit(0, 2, 5);
        check(f.trace == "MDCEFADE" && !f.count(policy) && f.count(f.objects.MakeTechnology(&player, 4)) == 1 &&
              f.count(f.objects.MakeObject(5, 0, 2)) == 1, "policy obsolescence, player ID and belief argument order");
        relations.SetIsAllied(0, 1, 4, 1);
        check(f.count(alliance) == 1, "live relation start");
        relations.SetIsAllied(0, 1, -1, 2);
        s.commemoration_begun.Emit(42, 0);
        check(!f.count(alliance) && f.count(game) == 1 && f.count(commemoration) == 1,
              "live relation end and commemoration");
        s.commemoration_ended.Emit(42, 0);
        const auto first = f.objects.pool.GetNextInstanceId();
        for (int id : {-1, 3, 99}) {
            s.unit_hut_effect.Emit(&f.unit, GoodyHutTypes{id});
            s.plot_hut_effect.Emit(site, GoodyHutTypes{id});
        }
        s.unit_hut_effect.Emit(nullptr, GoodyHutTypes{16});
        s.plot_hut_effect.Emit(nullptr, GoodyHutTypes{16});
        f.tile.owner = -1;
        s.plot_hut_effect.Emit(site, GoodyHutTypes{16});
        f.tile.owner = 0;
        f.tile.city_id = 4;
        s.plot_hut_effect.Emit(site, GoodyHutTypes{16});
        f.tile.city_id = f.key.id;
        check(f.objects.pool.GetNextInstanceId() == first, "missing definition, modifier, owner or city allocates nothing");
        s.unit_hut_effect.Emit(&f.unit, GoodyHutTypes{16});
        s.plot_hut_effect.Emit(site, GoodyHutTypes{16});
        check(!f.count(commemoration) && f.count(game) == 1 && f.trace == "MDCEFADEAGAGAG" &&
              f.count(f.objects.MakeObject(&f.unit)) == 2 && f.count(f.objects.MakeObject(&f.city)) == 2,
              "ordered attachment to the live unit and the plot's owning city");

        GameCore::Player::Goody_Hut hut{f.grants};
        Movement::Relations borders;
        healing_tests::Log health;
        ImprovementEntry::Rules entry{f.build, borders, health};
        f.grants.entry = &entry;
        entry.villages[0] = &hut;
        hut.plots = &f.yields;
        hut.types = {{1, 9, {{11, 1}}}};
        hut.Initialize(0);
        f.config.slots[0].SetAsHuman();
        bool promote = false, notify = false;
        PromotionUnitType types[4]{};
        PlayerPromotions promotions{f.gameplay, 5, types, {}};
        GameCore::Unit::Experience xp{f.unit, f.unit.health, promotions, promote, notify};
        xp.level = 2;
        Village::Experience view{xp};
        hut.experience = [&](const auto& unit) -> Village::Experience& {
            check(&unit == &f.unit, "resolved unit experience");
            return view;
        };
        hut.recon_types.insert(f.unit.type);
        hut.complete_movement = [&](auto&) {
            check(hut.m_applyingGoody && !xp.points && f.gameplay.calls == 2, "selection precedes movement completion");
            f.trace += 'M';
        };
        auto offUnit = s.unit_trigger_goody_hut.Subscribe([&](const auto* unit, int id) {
            check(unit == &f.unit && id == 11 && xp.points == 20, "unit reward precedes history and recon XP");
            f.trace += 'U';
            hut.ApplyGoodyHut(&f.unit, nullptr, 9);
        });
        hut.ApplyGoodyHut(&f.unit, nullptr, 9);
        offUnit();
        check(xp.points == 25 && f.gameplay.calls == 2 && !hut.m_applyingGoody, "recon XP after trigger without a second draw pair");
        hut.types.front().subtypes.front().index = 5;
        f.grants.economic = Economic{150};
        Village::Plot plot{f.p.location, 0, f.key.id};
        auto offPlot = s.plot_trigger_goody_hut.Subscribe([&](const auto* value, int id) {
            check(value == &plot && id == 5 && f.grants.State(0).treasury.GetGoldBalance() == 60 * 256,
                  "game-speed adjusted city reward before plot history");
            f.trace += 'P';
        });
        hut.ApplyGoodyHut(nullptr, &plot, 9);
        offPlot();
        f.grants.entry = nullptr;

        const auto previous = f.trace;
        const auto city_owner = f.objects.MakeObject(&f.city);
        const auto city_modifiers = f.count(city_owner);
        s.belief_added_to_pantheon.Emit(-1, 7, 5);
        s.improvement_constructed.Emit(nullptr, GameCore::ImprovementInitializationParameters{6});
        s.district_destroyed.Emit(nullptr);
        s.city_destroyed.Emit(nullptr);
        relations.effects.alliance_declared.Emit(0, -1, 4);
        check(f.trace == previous, "invalid event does not attach new effects");
        check(f.count(city_owner) == city_modifiers, "invalid event leaves existing city modifiers unchanged");
        s.belief_added_to_pantheon.Emit(0, 7, 5);
        f.objects.rules[{ev::Source::improvement, 6}] = {65, {"A"}};
        s.improvement_constructed.Emit(&f.p, GameCore::ImprovementInitializationParameters{6});
        auto improvement = ev::MakeObject(f.objects, GameEffects::ImprovementReference(f.cities, &f.p, 6));
        f.objects.rules[{ev::Source::district, 5}] = {66, {"C"}};
        s.district_constructed.Emit(&f.district, true);
        auto district = f.objects.MakeObject(f.district.native);
        check(f.count(f.objects.MakeObject(5, 0, 7)) == 1 && f.count(improvement) == 1 && f.count(district) == 1,
              "converted references attach modifiers to the right owners");
        s.district_destroyed.Emit(&f.district);
        check(!f.count(district) && f.count(improvement) == 1, "district destruction preserves improvement");
        s.city_destroyed.Emit(&f.city);
        check(!f.count(improvement) && !f.count(f.objects.MakeObject(&f.city)), "city destruction removes linked modifiers");
    }
    subscriptions(false);
    s.game_started.Emit();
    s.unit_hut_effect.Emit(&f.unit, GoodyHutTypes{16});
    s.plot_hut_effect.Emit(site, GoodyHutTypes{16});
    s.belief_added_to_religion.Emit(0, 2, 5);
    check(f.trace == "MDCEFADEAGAGAGMUPEAC" && f.gameplay.calls == 4, "teardown prevents later dispatch and RNG");
}
} // namespace

int main() {
    pool();
    movement_signals();
    alliances();
    initialization_hooks();
    annexation();
    activation();
    agenda();
    compliment();
    works();
    village_references();
    registration();
}

// XP2 test 0x2335090 ObjectPool::~ObjectPool
