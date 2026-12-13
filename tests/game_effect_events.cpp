#include "c6/game_effect_events.hpp"
#include "c6/city_requirements.hpp"
#include "c6/diplomatic_collections.hpp"
#include "c6/great_activation.hpp"
#include "c6/player_events.hpp"
#include "c6/relations.hpp"
#include "effect_owner_fixture.hpp"

#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::modifiers;

struct Token : ModifierObject {
    Token(Id key, bool temp = false) : ModifierObject(0), key(key) { temporary = temp; }
    bool Equal(const ModifierObject& other) const override {
        return key == static_cast<const Token&>(other).key;
    }
    Id key;
};

void pool() {
    ObjectPool pool;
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
    initialization::StartingUnit a{4, 1, 27}, b{4, 1, 28}, c{1, 1, 27};
    std::string trace;
    {
        GameEventHandler events;
        events.BindMovement(moved);
        events.Listen([&] { trace += 'X'; });
        auto off = events.WhenUnitMoves(unit_lifetime::GetComponentID(a),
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
    check(trace == "UABAX" && moved.Empty(), "disconnect subscriptions on destruction");
}

struct HookFixture : OwnerFixture {
    std::string trace;
    ModifierSystem system;
    EventRules rules{objects, system};
    collections::Roster roster{};
    requirements::CitySignals signals;
    GameEventHandler events;

    HookFixture() {
        auto collection = std::make_shared<CollectionFactory>();
        collection->create = [](const Object& target) {
            auto owner = std::make_shared<Owner>();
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
            std::make_shared<DynamicModifierFactory>(Resolve{}, collection, effect);
        for (auto name : {"A", "B", "C", "D", "E", "F", "G"}) {
            auto def = std::make_shared<SimpleModifierDefinition>();
            def->id = name;
            def->type = name[0] == 'B' ? 99 : 12;
            system.AddModifierDefinition(def);
        }
    }

    std::size_t count(const Object& obj) { return system.GetModifiersOwnedBy(obj).size(); }
};

void alliances() {
    HookFixture f;
    diplomacy::DiplomaticRelations relations{2};
    diplomacy::PlayerDiplomacy players[2];
    for (Id i = 0; i < 2; ++i) {
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    relations.level_two = 10;
    relations.level_three = 20;
    auto owner = f.objects.pool.Share(std::make_shared<Token>(1));
    const collections::AllianceReference ref{0, 1, 4};
    AllianceEffects effects{f.system, relations, [&](const auto& key) {
        check(key == ref, "preserved alliance order");
        f.trace += '+';
        return owner;
    }, {{4, 2, "C"}, {3, 1, "D"}, {4, 1, "B"}, {4, 1, "A"}, {4, 3, "G"}}};
    owner->GetOnDestroyed().Subscribe([&](const Object& object) {
        check(object == owner && !f.count(owner), "cleared alliance before destruction signal");
        f.trace += '-';
    });
    auto& e = f.events;
    for (auto key : {collections::AllianceReference{-1, 1, 4}, {0, -1, 4}, {0, 1, -1}}) {
        e.OnAllianceStarted_AttachGameEffects(effects, key);
        e.OnAllianceEnded_DetachGameEffects(effects, key);
    }
    e.OnAllianceStarted_AttachGameEffects(effects, {0, 1, 6});
    e.OnAllianceLeveled_ReapplyGameEffects(effects, 0, 1, 2);
    check(f.trace.empty(), "invalid, absent or empty alliance");
    e.OnAllianceStarted_AttachGameEffects(effects, ref);
    check(f.trace == "+A" && f.count(owner) == 1, "level one selection");
    e.OnAllianceEnded_DetachGameEffects(effects, ref);
    check(f.trace == "+A+-", "direct end");
    f.trace.clear();
    relations.effects.signal = [&](auto signal, Id first, Id second, Id value) {
        e.OnRelationSignal(effects, signal, first, second, value);
    };
    relations.SetIsAllied(0, 1, 4, 1);
    players[0].ChangeAlliancePointsWithPlayer(1, 10);
    e.OnAllianceLeveled_ReapplyGameEffects(effects, 0, 1, 3);
    check(f.trace == "+A+-+AC" && f.count(owner) == 2, "live level, cumulative ordered reattachment");
    relations.points_multiplier = 10;
    relations.friendship_limit = 30;
    const Id living[] = {0, 1};
    relations.DoTurn(2, living);
    relations.SetIsAllied(0, 1, -1, 2);
    check(f.trace == "+A+-+AC+-+ACG+-" && !f.count(owner) && !f.gameplay.calls, "signal teardown");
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
    auto game = f.objects.pool.Share(std::make_shared<Token>(8));
    rules.game_object = [&](Id type, Id id) {
        check(!type && !id, "primary game object");
        return game;
    };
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
    auto old = f.objects.pool.Share(std::make_shared<ev::ImprovementObject>(
        ev::ImprovementReference{f.cities, &f.p, 0}));
    old->GetOnDestroyed().Subscribe([&](const Object&) { f.trace += '-'; });
    f.cities.plots.at(f.p.index).purchased = WorkerCityID{1, 25};
    e.OnPlotAnnexed_ReapplyGameEffects(rules, f.p, f.key);
    check(f.trace == "-" && f.objects.pool.GetNextInstanceId() == 2, "remove before missing definition");
    f.defs.improvements.push_back({42});
    e.BindAnnexation(rules, f.signals);
    f.signals.plot_annexed.Emit(1, nullptr, &f.p, f.key);
    const auto current = f.objects.pool.Share(std::make_shared<ev::ImprovementObject>(
        ev::ImprovementReference{f.cities, &f.p, 0}));
    check(f.trace == "--AC" && f.count(current) == 2 && !f.count(old), "old city then live improvement");
    f.objects.rules.clear();
    f.cities.plots.at(f.p.index).purchased = f.key;
    e.OnPlotAnnexed_ReapplyGameEffects(rules, f.p, {1, 25});
    check(!f.count(current) && !f.count(old) && !f.gameplay.calls, "empty query still clears previous effects");
}

void activation() {
    HookFixture f;
    great_people::GreatPeople people{.individuals = {{0, 0}}};
    relics::Rules rules;
    relics::Culture culture{f.gameplay, rules, 31};
    great_people::GreatActivation state{people, f.cities, culture};
    state.actions.resize(1);
    const ZoningDefinition definitions[1]{};
    const Id replacements[] = {f.state.type};
    PlayerDistrictProduction districts{definitions, {}};
    districts.build_districts = replacements;
    state.districts[0] = &districts;
    state.actions[0].district = 0;
    state.wonder_district = f.state.type;
    state.sites[f.p.index].district = &f.district;
    auto& unit = f.unit;
    unit.operations.location = f.p.location;
    auto& units = f.grants.occupants;
    units.AddUnit({0, unit.id}, f.p.location, 0, f.map);
    f.grants.State(0).movement.units[unit.id].combat = 0;
    for (std::uint32_t id : {43, 44, 45, 46}) {
        auto& owner = f.grants.State(1);
        owner.units.try_emplace(id, 1, 1, id);
        auto& move = owner.movement.units[id];
        move.combat = 3;
        move.domain = id == 44 ? 1 : 2;
        units.AddUnit({1, id}, f.p.location, id == 43 ? 1 : 0, f.map);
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
    check(f.trace == "ACDEFG" && f.count(f.objects.MakeObject(&f.district)) == 2 &&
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
} // namespace

int main() {
    pool();
    movement_signals();
    alliances();
    initialization_hooks();
    annexation();
    activation();
}

#if 0 // XP2 scaffold
// GameEffects::GameEventHandler
// XP2 test 0x23de2b0
void test_0x23de2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de2b0";
}
// XP2 test 0x23e7cf0
void test_0x23e7cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7cf0";
}
// XP2 test 0x23e2db0
void test_0x23e2db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e2db0";
}
// XP2 test 0x23e6ff0
void test_0x23e6ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e6ff0";
}
// XP2 test 0x23e77a0
void test_0x23e77a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e77a0";
}
// XP2 test 0x23e7a70
void test_0x23e7a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23e7a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ObjectPool
// XP2 test 0x2335090
void test_0x2335090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2335090";
}
#endif // XP2 scaffold
