#include "c6/combat_effects.hpp"
#include "c6/game_effects_interfaces_objects.hpp"

#include "c6/city_transfer.hpp"
#include "c6/combat_collections.hpp"
#include "c6/relations.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::combat;
using namespace c6::modifiers;
namespace init = c6::initialization;
namespace col = c6::modifiers::collections;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void support() {
    c6::test::ConstructionFixture f;
    c6::city_transfer::World world{f.cities};
    c6::PlayerBuildingProduction a, b;
    world.city_rules[0].buildings = &a;
    world.city_rules[1].buildings = &b;
    a.build_buildings = {1, 1, -1};
    b.build_buildings = {0, 2, 2};
    auto& buildings = f.city.buildings;
    buildings.entries.resize(3);
    buildings.entries[1].units_supported = INT16_MAX;
    AdjustNumUnitsSupported effect;
    check(effect.Initialize() && effect.Apply(f.city, world) && effect.Remove(f.city, world) &&
          effect.building == -1 && effect.amount == 0, "unresolved building");
    check(effect.Initialize(0, 511) && effect.Apply(f.city, world) && effect.building == 1 &&
          buildings.GetNumUnitsSupported(1) == INT16_MIN && !buildings.HasBuilding(1),
          "apply maps to the owner's replacement even when unbuilt");
    f.city.key.owner = 1;
    check(effect.Remove(f.city, world) && effect.building == 2 && buildings.GetNumUnitsSupported(2) == -2 &&
          buildings.GetNumUnitsSupported(1) == INT16_MIN, "remove remaps the saved index with the new owner");
    f.city.key.owner = 0;
    check(effect.Apply(f.city, world) && effect.building == -1 && effect.Remove(f.city, world) &&
          buildings.GetNumUnitsSupported(2) == -2, "replacement sentinel skips writes");

    const Id prerequisites[]{1};
    c6::TrainingDefinition units[1]{};
    units[0].prerequisite_buildings = prerequisites;
    c6::PlayerUnitProduction costs;
    c6::UnitTraining training{units, costs, nullptr};
    training.buildings = &buildings;
    f.queue.effects.units = &training;
    buildings.entries[1].location = 5;
    buildings.entries[1].units_supported = 0;
    check(!f.queue.CanTrain(0, 0, false) && effect.Initialize(0, 256) && effect.Apply(f.city, world) &&
          f.queue.CanTrain(0, 0, false) && effect.Remove(f.city, world) && !f.queue.CanTrain(0, 0, false),
          "training checks the live support limit on the replacement building");
}

std::shared_ptr<SimpleModifierDefinition> definition(ModifierArguments arguments = {}) {
    auto def = std::make_shared<SimpleModifierDefinition>();
    def->id = "stack";
    def->arguments = std::move(arguments);
    return def;
}

struct Fixture : c6::test::ConstructionFixture {
    init::StartingUnit a{0, 1, 7}, d{1, 2, 8};
    Object owner = std::make_shared<ModifierObject>(40);
    Object subject = std::make_shared<ProposalObject>(StrengthProposal{a.health, d.health, nullptr, CombatType::melee});
    StrengthProposal& info = static_cast<ProposalObject&>(*subject).EditCombat();
    init::Player& player = game.players[0];
    ProposalBindings data{game};

    void unchanged_rng() const {
        check(gameplay.GetSeed() == 117 && gameplay.GetCallCount() == 0 &&
              map_rng.GetSeed() == 339 && map_rng.GetCallCount() == 0, "unexpected random draw");
    }

    Fixture() {
        gameplay.Initialize(117);
        map_rng.Initialize(339);
        player.id = 0;
        data.player = [this](const Object& o) { return o == owner ? &player : nullptr; };
        data.unit = [this](const Object& o) { return o == owner ? &a : nullptr; };
        data.owner_game = [this](const Object& o) { return o == owner ? &game : nullptr; };
        data.unit_type = [](std::string_view key) { return key == "recruit" ? 23 : -1; };
        data.yield_type = [](std::string_view key) { return key == "gold" ? 3 : -1; };
    }
};

void proposal_interfaces() {
    Fixture f;
    events::Objects owners{f.cities, f.yields, {}};
    CombatProposals proposals;
    proposals.objects = &owners;
    f.info.attack = -7;
    f.info.attack_yields.emplace_back(2, 33, 1, 0);
    f.info.defense_yields.emplace_back(3, -5, 0, 1);
    StrengthProposal copy(f.info);
    copy.attack_yields.clear();
    copy.defense_yields.front().yield = 5;
    check(copy.attack == -7 && copy.attacker == f.info.attacker && f.info.attack_yields.size() == 1 &&
          f.info.defense_yields.front().yield == 3, "proposal copies both independent yield lists");
    proposals.ProposeCombat(copy);
    auto& proposal = dynamic_cast<ProposalObject&>(*proposals.GetCollection().front());
    int reports = 0;
    owners.unsupported_interface = [&](const ModifierObject& source, ObjectTypeId type) {
        check(&source == &proposal && type == ObjectTypeId{}, "unsupported interface report");
        ++reports;
    };
    check(proposal.QueryInterface(events::IProposedCombatInterface::GetInterfaceTypeId(), true) ==
              static_cast<ProposedCombatInterface*>(&proposal) &&
          proposal.QueryInterface(events::IPlotInterface::GetInterfaceTypeId(), true) ==
              static_cast<events::PlotInterface*>(&proposal) &&
          proposal.QueryInterface(events::IGameInterface::GetInterfaceTypeId(), true) ==
              static_cast<events::GameInterface*>(&proposal) && proposal.IsFixedLocation() &&
          proposal.GetGame() == &f.game && proposal.EditGame() == &f.game, "live proposal interfaces");
    check(!proposal.QueryInterface({}, false) && !reports && !proposal.QueryInterface({}, true) &&
          reports == 1, "only requested misses report");
    f.unchanged_rng();
}

void player_strength() {
    Fixture f;
    AdjustPlayerStrengthModifier effect{f.data};
    effect.context = f.owner;
    const auto key = init::MakeHash("battles");
    f.game.lists.ever_majors = {0, 1, 2};
    f.config.turn_limit = 0x026a0850;
    f.game.max_turns = 75;
    int dates = 0;
    f.config.turn_from_date = [&](auto...) { ++dates; return 25; };
    auto def = definition({{"Amount", "-1.5"}, {"StackPercent", "50"}, {"Key", "battles"},
        {"Scalar", "1.5"}, {"Max", "4"}, {"InversePlayerScaling", "true"},
        {"AdvancedStartMultiplier", "15"}});
    f.subject->MarkAsAffected("stack", 2);
    f.subject->MarkAsAffected("stack", 3);
    f.subject->MarkAsAffected("irrelevant", 4);
    f.a.EditDynamicProperties()[key].Set(-3);
    f.player.EditDynamicProperties()[key].Set(22);
    f.game.EditDynamicProperties()[key].Set(7);
    check(effect.GetTypeName() == "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER" &&
          effect.Initialize(def) && effect.SupportsRemove(), "strength parameters");
    effect.AttachModifier(10);
    effect.BeforeUpdate(10);
    // -2 + (-1)^2 + trunc(15*25/100) + floor(-3*1.5/3)
    check(effect.Apply(f.subject) && !f.info.attack && dates == 3, "unit property takes precedence");
    f.a.EditDynamicProperties()[key].Set(0);
    check(effect.Apply(f.subject) && f.info.attack == 6, "zero falls through to a capped player property");
    f.player.EditDynamicProperties().clear();
    check(effect.Apply(f.subject) && f.info.attack == 11, "game property fallback");
    effect.AfterUpdate(10);
    effect.DetachModifier(10);
    f.game.EditDynamicProperties().clear();
    check(effect.Remove(f.subject) && f.info.attack == 6 && effect.Remove(f.subject) &&
          f.info.attack == 1 && dates == 9, "removal retains the latest total without re-evaluation");
    check(effect.Apply(f.owner) && effect.Remove(f.subject) && f.info.attack == 1,
          "non-proposal clears saved total");
    effect.context.reset();
    check(effect.Apply(f.subject) && effect.Remove(f.subject) && f.info.attack == 1, "no owner player");
    effect.context = f.owner;
    f.config.turn_limit = init::none;
    f.player.id = 1;
    f.player.EditDynamicProperties()[key].Set(3);
    check(effect.Initialize(definition({{"Amount", "10"}, {"Key", "battles"},
          {"InversePlayerScaling", "1"}, {"AdvancedStartMultiplier", "80"}})) &&
          effect.Apply(f.subject) && f.info.defense == 10 && dates == 10,
          "Q8 one-third percentage loses a remainder before scaling three");
    f.game.lists.ever_majors.pop_back();
    check(effect.Apply(f.subject) && f.info.defense == 21, "live major count");
    check(effect.Initialize(definition()) && effect.Remove(f.subject) && effect.Apply(f.subject) &&
          f.info.defense == 21, "default arguments reset saved amount and disable properties");
    f.unchanged_rng();
}

void player_limits() {
    Fixture f;
    AdjustPlayerStrengthModifier effect{f.data};
    effect.context = f.owner;
    const auto key = init::MakeHash("score");
    f.config.turn_limit = 0x026a0850;
    f.config.turn_from_date = [](auto...) { return 1024; };
    f.game.max_turns = 1024;
    f.game.EditDynamicProperties()[key].Set(12);
    f.data.owner_game = {};
    check(effect.Initialize(definition({{"AdvancedStartMultiplier", "4194305"}, {"Key", "score"}})) &&
          effect.Apply(f.subject) && f.info.attack == 0,
          "turn product wraps before division and missing game interface stops fallback");
    f.player.EditDynamicProperties()[key].Set(0x01000003);
    check(effect.Apply(f.subject) && f.info.attack == 3, "property wraps on conversion to Q8");
    f.subject->MarkAsAffected("stack", 1);
    f.subject->MarkAsAffected("stack", 2);
    check(effect.Initialize(definition({{"Amount", "50000"}, {"StackPercent", "200"}})) &&
          effect.Apply(f.subject) && f.info.attack == INT32_MIN + 50003 &&
          effect.Remove(f.subject) && f.info.attack == 3, "overflowing power and wrapped removal");

    // Captured initialization parameters in player-strength-modifier-source.json.
    // Each receives an independent synthetic proposal without eligibility filtering.
    for (Id amount : {0, 0, 10, 5, 5, 10, 5, 100}) {
        auto subject = std::make_shared<ProposalObject>(StrengthProposal{f.a.health, f.d.health, nullptr,
            CombatType::melee});
        check(effect.Initialize(definition({{"Amount", std::to_string(amount)}})) &&
              effect.Apply(subject) && subject->GetCombat().attack == amount &&
              effect.Remove(subject) && !subject->GetCombat().attack, "default stack and property fields");
    }
    f.unchanged_rng();
}

void sides() {
    Fixture f;
    AdjustAttackerStrengthModifier attack{f.data};
    AdjustDefenderStrengthModifier defense{f.data};
    auto def = definition({{"Amount", "5.5"}, {"StackPercent", "50"}});
    check(attack.GetTypeName() == "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER" &&
          defense.GetTypeName() == "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER" &&
          attack.Initialize(def) && defense.Initialize(def), "side effects initialize");
    check(attack.Apply(f.subject) && defense.Apply(f.subject) && f.info.attack == 5 && f.info.defense == 5,
          "zero stack count");
    f.subject->MarkAsAffected("stack", 1);
    check(attack.Remove(f.subject) && defense.Remove(f.subject) && !f.info.attack && !f.info.defense,
          "one stack removes only base");
    f.subject->MarkAsAffected("stack", 2);
    check(attack.Apply(f.subject) && defense.Apply(f.subject) && f.info.attack == 11 && f.info.defense == 11 &&
          attack.Remove(f.subject) && defense.Remove(f.subject) && f.info.attack == 4 && f.info.defense == 4,
          "application uses count and removal uses count minus one");
    f.info.attacker = f.info.defender = nullptr;
    check(!attack.Apply(f.subject) && !attack.Remove(f.subject) && !defense.Apply(f.subject) &&
          !defense.Remove(f.subject), "missing requested participants");
    check(attack.Apply(f.owner) && attack.Remove(f.owner) && defense.Apply(f.owner) && defense.Remove(f.owner),
          "non-proposal subject");
    f.info.attacking_district_owner = 4;
    f.info.defending_district_owner = 5;
    check(attack.Apply(f.subject) && defense.Apply(f.subject) && f.info.attack == 15 && f.info.defense == 15,
          "district owners");
    f.info.defending_district_owner = 4;
    f.info.defender = &f.d.health;
    check(defense.Remove(f.subject) && f.info.attack == 8 && f.info.defense == 15,
          "district precedes unit and owner selects strength field");
    check(attack.Initialize(definition({{"Amount", "50000"}, {"StackPercent", "200"}})) &&
          attack.Apply(f.subject) && f.info.attack == INT32_MIN + 50008, "float conversion overflow");
    f.unchanged_rng();
}

void alliances() {
    Fixture f;
    col::AllianceReference pair{1, 0, 4};
    f.data.alliance = [&](const Object& o) -> std::optional<col::AllianceReference> {
        if (o == f.owner) return pair;
        return {};
    };
    AdjustAlliancePlayerStrengthModifier effect{f.data};
    check(effect.GetTypeName() == "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER" &&
          effect.Initialize(definition({{"Amount", "-0.5"}})) && effect.Apply(f.subject) &&
          !f.info.defense, "missing alliance");
    effect.context = f.owner;
    check(effect.Apply(f.subject) && f.info.defense == -1 && !f.info.attack, "first participant wins");
    pair.first = 3;
    check(effect.Remove(f.subject) && f.info.attack == 1 && f.info.defense == -1, "second ally on removal");
    pair.second = 5;
    check(effect.Apply(f.subject) && f.info.defense == -2 && effect.Remove(f.owner),
          "absent second member still reaches the defender fallback");
}

void capture() {
    Fixture f;
    AdjustUnitCombatUnitCapture effect{f.data};
    effect.context = f.owner;
    check(effect.GetTypeName() == "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE" &&
          effect.Initialize(definition({{"CanCapture", "true"}, {"UnitType", "recruit"}})) &&
          effect.Apply(f.subject) && f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == 23,
          "capture proposal");
    f.info.SetCaptureUnitType(4);
    check(effect.Remove(f.subject) && !f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == 23,
          "remove writes the original type with inverted flag");
    check(effect.Initialize(definition()) && effect.Apply(f.owner) && effect.Remove(f.owner) &&
          effect.Apply(f.subject) && !f.info.CanCaptureCombatUnits() && effect.Remove(f.subject) &&
          f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == -1, "default capture fields");
}

void rewards() {
    Fixture f;
    AdjustUnitPostCombatYield effect{f.data};
    auto def = definition({{"YieldType", "gold"}, {"PercentDefeatedStrength", "-2.25"},
        {"OnlyWhenDefeatedEarlierEraUnit", "true"}, {"ReligiousCombat", "1"}});
    check(effect.GetTypeName() == "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD" && effect.SupportsRemove() &&
          effect.Initialize(def) && !effect.Apply(f.subject) && f.info.attack_yields.empty(), "missing owner");
    effect.context = f.owner;
    effect.AttachModifier(4);
    effect.BeforeUpdate(4);
    check(!effect.Apply(f.owner) && !effect.Apply(f.subject) && !effect.Apply(f.subject) &&
          f.info.attack_yields.size() == 2 && !effect.Remove(f.subject), "always false after append");
    effect.AfterUpdate(4);
    effect.DetachModifier(4);
    const auto& row = f.info.GetPostCombatYields(0).at(1);
    check(row.yield == 3 && row.percent_defeated_strength == -3 && row.earlier_era_only && row.religious,
          "removal and hooks leave the ordered rewards intact");
    f.player.id = 1;
    check(effect.Initialize(definition()) && !effect.Apply(f.subject) && f.info.defense_yields.size() == 1,
          "live owner selects defense");
    const auto& empty = f.info.GetPostCombatYields(1).front();
    check(empty.yield == -1 && !empty.percent_defeated_strength && !empty.earlier_era_only && !empty.religious,
          "missing definition still appends defaults");
}

void dispatch() {
    Fixture f;
    col::Roster players;
    players.player_id = [&](const Object& owner) -> std::optional<Id> {
        if (owner == f.owner) return 0;
        return {};
    };
    c6::congress::EmergencyStore store;
    c6::diplomacy::DiplomaticRelations diplomacy{2};
    col::DiplomaticRoster groups{players, store, diplomacy};
    ModifierSystem system;
    CombatProposals proposals{&system};
    col::CombatRoster roster{groups, proposals};
    auto collection = roster.Factory(1, "COLLECTION_PLAYER_COMBAT");
    auto attach = [&](std::uint32_t type, std::string_view name, ModifierArguments args) {
        auto factory = f.data.Factory(type, name);
        auto def = definition(std::move(args));
        def->type = type;
        def->id = std::to_string(type);
        check(factory && factory->type == type && !factory->validate(def), "factory registration");
        system.GetLibrary().factories[type] = std::make_shared<DynamicModifierFactory>(
            Resolve{}, std::make_shared<CollectionFactory>(*collection), std::make_shared<EffectFactory>(*factory));
        auto result = system.AttachModifier(f.owner, def, true);
        check(result.modifier && !result.code, "attached to combat collection");
    };
    check(!f.data.Factory(0, "unregistered") && collection, "unknown combat effect");
    f.data.alliance = [&](const Object& owner) -> std::optional<col::AllianceReference> {
        if (owner == f.owner) return col::AllianceReference{0, 2, 4};
        return {};
    };
    attach(2, AdjustPlayerStrengthModifier::GetTypeName(), {{"Amount", "4"}, {"StackPercent", "50"}});
    attach(3, AdjustDefenderStrengthModifier::GetTypeName(), {{"Amount", "-2"}});
    attach(4, AdjustUnitCombatUnitCapture::GetTypeName(), {{"CanCapture", "1"}, {"UnitType", "recruit"}});
    attach(5, AdjustUnitPostCombatYield::GetTypeName(), {{"YieldType", "gold"}});
    attach(6, AdjustAttackerStrengthModifier::GetTypeName(), {{"Amount", "5"}});
    attach(7, AdjustAlliancePlayerStrengthModifier::GetTypeName(), {{"Amount", "3"}});
    MeleeContext ctx{};
    ctx.proposals = &proposals;
    ctx.proposal_id = proposals.ProposeCombat(f.info);
    const auto* active = proposals.GetCombatInfo(ctx.proposal_id);
    check(active && active->CanCaptureCombatUnits() && active->GetCaptureUnitType() == 23 &&
          active->GetPostCombatYields(0).size() == 1 && proposals.GetModifiers(ctx.proposal_id).size() == 6,
          "proposal collection receives all six effects");
    check(GetAttackStrengthModifier(f.a.health, f.d.health, ctx) == 14 * 256 &&
          GetDefenseStrengthModifier(f.d.health, f.a.health, ctx) == -2 * 256,
          "subject marked before stacking and live strength queries");
    proposals.ForgetCombat(ctx.proposal_id);
    check(!proposals.GetCombatInfo(ctx.proposal_id) &&
          !GetAttackStrengthModifier(f.a.health, f.d.health, ctx), "temporary proposal cleaned up");
    system.ClearAllModifiers();
    f.unchanged_rng();
}
} // namespace

int main() try {
    support();
    proposal_interfaces();
    player_strength();
    player_limits();
    sides();
    alliances();
    capture();
    rewards();
    dispatch();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAlliancePlayerStrengthModifier
// XP2 test 0x2574c30
void test_0x2574c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2574c30";
}
// XP2 test 0x2435870
void test_0x2435870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435870";
}
// XP2 test 0x24358a0
void test_0x24358a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24358a0";
}
// XP2 test 0x23a1a50
void test_0x23a1a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a1a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAttackerStrengthModifier
// XP2 test 0x25751a0
void test_0x25751a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25751a0";
}
// XP2 test 0x24358c0
void test_0x24358c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24358c0";
}
// XP2 test 0x24358f0
void test_0x24358f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24358f0";
}
// XP2 test 0x23a1c50
void test_0x23a1c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a1c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDefenderStrengthModifier
// XP2 test 0x25803a0
void test_0x25803a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25803a0";
}
// XP2 test 0x2435d10
void test_0x2435d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435d10";
}
// XP2 test 0x2435d40
void test_0x2435d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435d40";
}
// XP2 test 0x23a4350
void test_0x23a4350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumUnitsSupported
// XP2 test 0x2431f60
void test_0x2431f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431f60";
}
// XP2 test 0x2492140
void test_0x2492140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2492140";
}
// XP2 test 0x234de10
void test_0x234de10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234de10";
}
// XP2 test 0x234de20
void test_0x234de20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234de20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStrengthModifier
// XP2 test 0x249cfe0
void test_0x249cfe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249cfe0";
}
// XP2 test 0x24323a0
void test_0x24323a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24323a0";
}
// XP2 test 0x24323d0
void test_0x24323d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24323d0";
}
// XP2 test 0x2350290
void test_0x2350290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350290";
}
// XP2 test 0x2350940
void test_0x2350940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350940";
}
// XP2 test 0x2350970
void test_0x2350970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350970";
}
// XP2 test 0x2350980
void test_0x2350980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackRange
// XP2 test 0x2432bd0
void test_0x2432bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432bd0";
}
// XP2 test 0x24b1140
void test_0x24b1140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b1140";
}
// XP2 test 0x23554d0
void test_0x23554d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23554d0";
}
// XP2 test 0x23554e0
void test_0x23554e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23554e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWallsPromotionClass
// XP2 test 0x24384a0
void test_0x24384a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24384a0";
}
// XP2 test 0x2610da0
void test_0x2610da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2610da0";
}
// XP2 test 0x23d7890
void test_0x23d7890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7890";
}
// XP2 test 0x23d78a0
void test_0x23d78a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d78a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatUnitCapture
// XP2 test 0x2593db0
void test_0x2593db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2593db0";
}
// XP2 test 0x24364b0
void test_0x24364b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24364b0";
}
// XP2 test 0x24364e0
void test_0x24364e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24364e0";
}
// XP2 test 0x23a9020
void test_0x23a9020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass
// XP2 test 0x2438510
void test_0x2438510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438510";
}
// XP2 test 0x2611860
void test_0x2611860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2611860";
}
// XP2 test 0x23d7af0
void test_0x23d7af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7af0";
}
// XP2 test 0x23d7b00
void test_0x23d7b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass
// XP2 test 0x2438550
void test_0x2438550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438550";
}
// XP2 test 0x2612320
void test_0x2612320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2612320";
}
// XP2 test 0x23d7ca0
void test_0x23d7ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7ca0";
}
// XP2 test 0x23d7cb0
void test_0x23d7cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d7cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatYield
// XP2 test 0x2614e40
void test_0x2614e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2614e40";
}
// XP2 test 0x2438660
void test_0x2438660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438660";
}
// XP2 test 0x2438680
void test_0x2438680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438680";
}
// XP2 test 0x23d83f0
void test_0x23d83f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d83f0";
}
// XP2 test 0x23d8630
void test_0x23d8630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8630";
}
// XP2 test 0x23d8640
void test_0x23d8640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8640";
}
// XP2 test 0x23d8650
void test_0x23d8650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8650";
}
#endif // XP2 scaffold
