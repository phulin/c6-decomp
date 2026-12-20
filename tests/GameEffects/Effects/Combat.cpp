#include "GameCore/City/Instance.hpp"
#include "AmountEffectFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "ModifierObjectViews.hpp"
#include "DefinitionContext.hpp"
#include "DiplomaticSubjects.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Collections/Combat.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "ConstructionFixture.hpp"

#include "Serialization/PropertyStream.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation::Combat;
using namespace Simulation::Modifiers;
namespace init = Simulation::Initialization;
namespace col = Simulation::Modifiers::Collections;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void support() {
    Simulation::Test::CityProductionFixture f;
    f.city.EditDistricts().Initialize(f.city, f.cities);
    Simulation::PlayerBuildingProduction a, b;
    f.cities.players[0].production = &a;
    f.cities.players[1].production = &b;
    auto row = std::make_unique<GameCore::Definition::Building>();
    row->SetBuildingType("BARRACKS");
    row->SetCollectionIndex(0);
    const_cast<GameCore::Definition::BuildingCollection&>(
        GameCore::Definitions::GetBuildingDefinitions()).push_back(std::move(row));
    a.build_buildings = {1, 1, -1};
    b.build_buildings = {0, 2, 2};
    auto& buildings = f.city.buildings;
    buildings.entries.resize(3);
    buildings.entries[1].units_supported = INT16_MAX;
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustNumUnitsSupported>(f, nullptr);
    check(effect->Apply(f.subject, 1) && effect->Remove(f.subject, 1) &&
          buildings.GetNumUnitsSupported(1) == INT16_MAX, "unresolved building");
    f.definition->arguments = {{"BuildingType", "BARRACKS"}, {"Amount", "1.99609375"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 1) &&
          buildings.GetNumUnitsSupported(1) == INT16_MIN && !buildings.HasBuilding(1),
          "apply maps to the owner's replacement even when unbuilt");
    f.city.key.owner = 1;
    check(effect->Remove(f.subject, 1) && buildings.GetNumUnitsSupported(2) == -2 &&
          buildings.GetNumUnitsSupported(1) == INT16_MIN, "remove remaps the saved index with the new owner");
    f.city.key.owner = 0;
    check(effect->Apply(f.subject, 1) && effect->Remove(f.subject, 1) &&
          buildings.GetNumUnitsSupported(2) == -2, "replacement sentinel skips writes");

    const Id prerequisites[]{1};
    Simulation::TrainingDefinition units[1]{};
    units[0].prerequisite_buildings = prerequisites;
    Simulation::PlayerUnitProduction costs;
    Simulation::UnitTraining training{units, costs, nullptr};
    training.buildings = &buildings;
    f.queue.effects.units = &training;
    buildings.entries[1].location = 5;
    buildings.entries[1].units_supported = 0;
    check(!f.queue.CanTrain(0, 0, false) && effect->Initialize(f.params) && effect->Apply(f.subject, 1) &&
          f.queue.CanTrain(0, 0, false) && effect->Remove(f.subject, 1) && !f.queue.CanTrain(0, 0, false),
          "training checks the live support limit on the replacement building");
}

std::shared_ptr<GameEffects::SimpleModifierDefinition> definition(ModifierArguments arguments = {}) {
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->id = "stack";
    def->arguments = std::move(arguments);
    return def;
}

struct Fixture : Simulation::Test::ConstructionFixture {
    GameCore::Unit::Instance& a = grants.State(0).units.try_emplace(7, GameCore::Unit::Instance{0, 1, 7}).first->second;
    GameCore::Unit::Instance d{1, 2, 8};
    Events::Objects objects{cities, yields, {}};
    GameEffects::Instance effects{objects.pool};
    Object owner;
    Object subject = std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{a.health, d.health, nullptr, CombatType::melee});
    GameEffects::ProposedCombat& info = *static_cast<GameEffects::Objects::ProposedCombat&>(*subject).EditCombat();
    GameCore::Player::Instance& player = game.players[0];
    ProposalBindings data{game};

    GameEffects::EffectParameters parameters(const Definition& def, const Object& context) {
        return {effects, std::make_shared<DefinitionRef>(def), context};
    }
    GameEffects::EffectParameters parameters(const Definition& def) { return parameters(def, owner); }

    void unchanged_rng() const {
        check(gameplay.GetSeed() == 117 && gameplay.GetCallCount() == 0 &&
              map_rng.GetSeed() == 339 && map_rng.GetCallCount() == 0, "unexpected random draw");
    }

    Fixture() {
        gameplay.Initialize(117);
        map_rng.Initialize(339);
        player.id = 0;
        processor.players[0].valid = true;
        game.player_to_index[0] = 0;
        data.effects = &effects;
        owner = objects.MakeObject(&a);
    }
};

void proposal_interfaces() {
    Fixture f;
    Events::Objects owners{f.cities, f.yields, {}};
    GameEffects::CombatProposals proposals;
    proposals.objects = &owners;
    f.info.attack = -7;
    f.info.attack_yields.emplace_back(2, 33, 1, 0);
    f.info.defense_yields.emplace_back(3, -5, 0, 1);
    GameEffects::ProposedCombat copy(f.info);
    copy.attack_yields.clear();
    copy.defense_yields.front().yield = 5;
    check(copy.attack == -7 && copy.attacker == f.info.attacker && f.info.attack_yields.size() == 1 &&
          f.info.defense_yields.front().yield == 3, "proposal copies both independent yield lists");
    proposals.ProposeCombat(copy);
    auto& proposal = dynamic_cast<GameEffects::Objects::ProposedCombat&>(*proposals.GetCollection().front());
    int reports = 0;
    owners.unsupported_interface = [&](const GameEffects::Objects::ModifierObject& source, ObjectTypeId type) {
        check(&source == &proposal && type == ObjectTypeId{}, "unsupported interface report");
        ++reports;
    };
    check(proposal.QueryInterface(GameEffects::IProposedCombatInterface::GetInterfaceTypeId(), true) ==
              static_cast<GameEffects::IProposedCombatInterface*>(&proposal) &&
          proposal.QueryInterface(GameEffects::IPlotInterface::GetInterfaceTypeId(), true) ==
              static_cast<GameEffects::IPlotInterface*>(&proposal) &&
          proposal.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
              static_cast<GameEffects::IGameInterface*>(&proposal) && proposal.IsFixedLocation() &&
          Simulation::Test::UsesCurrentGame(proposal) && proposal.GetInitializer() == &f.game, "live proposal interfaces");
    check(!proposal.QueryInterface({}, false) && !reports && !proposal.QueryInterface({}, true) &&
          reports == 1, "only requested misses report");
    f.unchanged_rng();
}

void identity_strength() {
    using GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity;
    Fixture f;
    f.processor.players[0].valid = true;
    Events::Objects objects{f.cities, f.yields, {}};
    auto owner = objects.MakeObject(&f.player);
    f.info.plot = f.p;
    auto subject = std::make_shared<GameEffects::Objects::ProposedCombat>(f.info, &objects);
    auto& combat = *subject->EditCombat();
    auto& rows = f.city.identity.accumulated;
    rows = {{GameCore::PlayerTypes(0), GameCore::FixedPoint::FromRaw(1), false},
            {GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(2), false}};
    GameEffects::Factories::EffectFactory<AdjustUnitStrengthFromCulturalIdentity> product;
    auto effect = product.Create(f.parameters(definition({{"Amount", "10.75"}, {"ThresholdPercent", "40.9"}}), owner));
    check(effect && effect->Apply(subject, 0) && combat.attack == 8 && !combat.defense, "whole identity before scaling");
    rows[0].xIdentityTotal.raw = 2;
    check(effect->Remove(subject, 0) && combat.attack == -2, "removal recomputes and caps current identity");
    f.plot.owner = -1;
    check(effect->Apply(subject, 0) && combat.attack == -2, "unowned plot");
    f.plot.owner = 0;
    f.plot.city_id = 43;
    check(effect->Remove(subject, 0) && combat.attack == -2, "missing city");
    f.plot.city_id = 42;
    check(effect->Initialize(f.parameters(definition({{"Amount", "5"}, {"ThresholdPercent", "0"}}), owner)) &&
          effect->Apply(subject, 0) && effect->Remove(subject, 0) && combat.attack == -2, "nonpositive threshold");
    auto factory = f.data.Factory(8, AdjustUnitStrengthFromCulturalIdentity::GetTypeName());
    check(factory.has_value(), "identity proposal factory");
    auto bound = factory->create(definition({{"Amount", "-5"}}), owner);
    check(bound && bound->apply(subject, 0) && combat.attack == -4 &&
          bound->remove(subject, 0) && combat.attack == -2, "default threshold and signed division");
    auto invalid = product.Create(f.parameters(definition({{"Amount", "10"}}),
        std::make_shared<GameEffects::Objects::ModifierObject>(5)));
    check(invalid && invalid->Apply(subject, 0) && invalid->Remove(f.owner, 0) && combat.attack == -2, "missing interfaces");
    f.unchanged_rng();
}

void proposal_owners() {
    Fixture f;
    for (auto name : {GameEffects::Effects::AdjustPlayerStrengthModifier::GetTypeName(), GameEffects::Effects::AdjustUnitCombatUnitCapture::GetTypeName(),
                      GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::GetTypeName()}) {
        auto factory = f.data.Factory(8, name);
        auto def = definition();
        def->id = "long proposal modifier identifier";
        auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(5);
        std::weak_ptr<GameEffects::Objects::ModifierObject> weak = owner;
        auto bound = factory->create(def, owner);
        owner.reset();
        check(bound && weak.use_count() == 1, "effect retains one owner");
        bound.reset();
        check(weak.expired(), "last binding releases the owner");
    }
}

void player_strength() {
    Fixture f;
    GameEffects::Effects::AdjustPlayerStrengthModifier effect;
    const auto key = GameCore::Utilities::MakeHash("battles");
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
    namespace wire = Simulation::MessageStream;
    std::stringstream saved;
    f.game.EditDynamicProperties()[key].Set(7);
    wire::WriteProperties(saved, f.game.GetDynamicProperties(), wire::PropertyKeys::names, wire::DefaultPropertyNames());
    f.game.EditDynamicProperties()[key].Set(-10);
    wire::ReadProperties(saved, f.game.EditDynamicProperties(), wire::DefaultPropertyNames());
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER" &&
          effect.Initialize(f.parameters(def)) && effect.SupportsRemove(), "strength parameters");
    effect.AttachModifier(10);
    effect.BeforeUpdate(10);
    // -2 + (-1)^2 + trunc(15*25/100) + floor(-3*1.5/3)
    check(effect.Apply(f.subject, 4) && !f.info.attack && dates == 3, "unit property takes precedence");
    f.a.EditDynamicProperties()[key].Set(0);
    check(effect.Apply(f.subject, 4) && f.info.attack == 6, "zero falls through to a capped player property");
    f.player.EditDynamicProperties().clear();
    check(effect.Apply(f.subject, 4) && f.info.attack == 11, "restored game property fallback");
    effect.AfterUpdate(10);
    effect.DetachModifier(10);
    f.game.EditDynamicProperties().clear();
    check(effect.Remove(f.subject, 4) && f.info.attack == 6 && effect.Remove(f.subject, 4) &&
          f.info.attack == 1 && dates == 9, "removal retains the latest total without re-evaluation");
    check(effect.Apply(f.owner, 4) && effect.Remove(f.subject, 4) && f.info.attack == 1,
          "non-proposal clears saved total");
    GameEffects::Effects::AdjustPlayerStrengthModifier unowned;
    check(unowned.Initialize(f.parameters(def, {})) && unowned.Apply(f.subject, 4) && unowned.Remove(f.subject, 4) &&
          f.info.attack == 1, "no owner player");
    f.config.turn_limit = init::none;
    f.player.id = 1;
    f.player.EditDynamicProperties()[key].Set(3);
    check(effect.Initialize(f.parameters(definition({{"Amount", "10"}, {"Key", "battles"},
          {"InversePlayerScaling", "1"}, {"AdvancedStartMultiplier", "80"}}))) &&
          effect.Apply(f.subject, 4) && f.info.defense == 10 && dates == 10,
          "Q8 one-third percentage loses a remainder before scaling three");
    f.game.lists.ever_majors.pop_back();
    check(effect.Apply(f.subject, 4) && f.info.defense == 21, "live major count");
    check(effect.Initialize(f.parameters(definition())) && effect.Remove(f.subject, 4) && effect.Apply(f.subject, 4) &&
          f.info.defense == 21, "default arguments reset saved amount and disable properties");
    f.unchanged_rng();
}

struct PlayerOnly final : GameEffects::Objects::ModifierObject, GameEffects::IPlayerInterface, Events::GameContext {
    explicit PlayerOnly(init::Initializer& game) : game(game) {}
    init::Initializer& game;
    init::Initializer* GetInitializer() const override { return &game; }
    GameCore::Player::Instance* EditPlayer() override { return &game.players[0]; }
    const GameCore::Player::Instance* GetPlayer() const override { return &game.players[0]; }
    GameCore::PlayerTypes GetPlayerId() const override { return GameCore::PlayerTypes(0); }
    GameEffects::IModifierObjectInterface* QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId& id,
                                                        bool) override {
        return id == IPlayerInterface::GetInterfaceTypeId() ? static_cast<IPlayerInterface*>(this) : nullptr;
    }
};

void player_limits() {
    Fixture f;
    GameEffects::Effects::AdjustPlayerStrengthModifier effect;
    const auto key = GameCore::Utilities::MakeHash("score");
    f.config.turn_limit = 0x026a0850;
    f.config.turn_from_date = [](auto...) { return 1024; };
    f.game.max_turns = 1024;
    f.game.EditDynamicProperties()[key].Set(12);
    f.owner = std::make_shared<PlayerOnly>(f.game);
    check(effect.Initialize(f.parameters(definition({{"AdvancedStartMultiplier", "4194305"}, {"Key", "score"}}))) &&
          effect.Apply(f.subject, 4) && f.info.attack == 0,
          "turn product wraps before division and missing game interface stops fallback");
    f.player.EditDynamicProperties()[key].Set(0x01000003);
    check(effect.Apply(f.subject, 4) && f.info.attack == 3, "property wraps on conversion to Q8");
    f.subject->MarkAsAffected("stack", 1);
    f.subject->MarkAsAffected("stack", 2);
    check(effect.Initialize(f.parameters(definition({{"Amount", "50000"}, {"StackPercent", "200"}}))) &&
          effect.Apply(f.subject, 4) && f.info.attack == INT32_MIN + 50003 &&
          effect.Remove(f.subject, 4) && f.info.attack == 3, "overflowing power and wrapped removal");

    // Captured initialization parameters in player-strength-modifier-source.json.
    // Each receives an independent synthetic proposal without eligibility filtering.
    for (Id amount : {0, 0, 10, 5, 5, 10, 5, 100}) {
        auto subject = std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{f.a.health, f.d.health, nullptr,
            CombatType::melee});
        check(effect.Initialize(f.parameters(definition({{"Amount", std::to_string(amount)}}))) &&
              effect.Apply(subject, 4) && subject->GetCombat()->attack == amount &&
              effect.Remove(subject, 4) && !subject->GetCombat()->attack, "default stack and property fields");
    }
    f.unchanged_rng();
}

void sides() {
    Fixture f;
    GameEffects::Effects::AdjustAttackerStrengthModifier attack;
    GameEffects::Effects::AdjustDefenderStrengthModifier defense;
    auto def = definition({{"Amount", "5.5"}, {"StackPercent", "50"}});
    check(std::string_view(attack.GetTypeName()) == "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER" &&
          std::string_view(defense.GetTypeName()) == "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER" &&
          attack.Initialize(f.parameters(def)) && defense.Initialize(f.parameters(def)), "side effects initialize");
    check(attack.Apply(f.subject, 4) && defense.Apply(f.subject, 4) && f.info.attack == 5 && f.info.defense == 5,
          "zero stack count");
    f.subject->MarkAsAffected("stack", 1);
    check(attack.Remove(f.subject, 4) && defense.Remove(f.subject, 4) && !f.info.attack && !f.info.defense,
          "one stack removes only base");
    f.subject->MarkAsAffected("stack", 2);
    check(attack.Apply(f.subject, 4) && defense.Apply(f.subject, 4) && f.info.attack == 11 && f.info.defense == 11 &&
          attack.Remove(f.subject, 4) && defense.Remove(f.subject, 4) && f.info.attack == 4 && f.info.defense == 4,
          "application uses count and removal uses count minus one");
    f.info.attacker = f.info.defender = nullptr;
    check(!attack.Apply(f.subject, 4) && !attack.Remove(f.subject, 4) && !defense.Apply(f.subject, 4) &&
          !defense.Remove(f.subject, 4), "missing requested participants");
    check(attack.Apply(f.owner, 4) && attack.Remove(f.owner, 4) && defense.Apply(f.owner, 4) && defense.Remove(f.owner, 4),
          "non-proposal subject");
    f.info.attacking_district_owner = 4;
    f.info.defending_district_owner = 5;
    check(attack.Apply(f.subject, 4) && defense.Apply(f.subject, 4) && f.info.attack == 15 && f.info.defense == 15,
          "district owners");
    f.info.defending_district_owner = 4;
    f.info.defender = &f.d.health;
    check(defense.Remove(f.subject, 4) && f.info.attack == 8 && f.info.defense == 15,
          "district precedes unit and owner selects strength field");
    check(attack.Initialize(f.parameters(definition({{"Amount", "50000"}, {"StackPercent", "200"}}))) &&
          attack.Apply(f.subject, 4) && f.info.attack == INT32_MIN + 50008, "float conversion overflow");
    f.unchanged_rng();
}

void alliances() {
    Fixture f;
    auto owner = std::make_shared<Simulation::Test::AllianceSubject>(4, col::AllianceReference{1, 0, 4});
    GameEffects::Effects::AdjustAlliancePlayerStrengthModifier effect;
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER" &&
          effect.Initialize(f.parameters(definition({{"Amount", "-0.5"}}))) && effect.Apply(f.subject, 4) &&
          !f.info.defense, "missing alliance");
    check(effect.Initialize(f.parameters(definition({{"Amount", "-0.5"}}), owner)), "alliance owner");
    check(effect.Apply(f.subject, 4) && f.info.defense == -1 && !f.info.attack, "first participant wins");
    owner->alliance.first = 3;
    check(effect.Remove(f.subject, 4) && f.info.attack == 1 && f.info.defense == -1, "second ally on removal");
    owner->alliance.second = 5;
    check(effect.Apply(f.subject, 4) && f.info.defense == -2 && effect.Remove(f.owner, 4),
          "absent second member still reaches the defender fallback");
}

void capture() {
    Fixture f;
    GameEffects::Effects::AdjustUnitCombatUnitCapture effect;
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE" &&
          effect.Initialize(f.parameters(definition({{"CanCapture", "true"}, {"UnitType", "recruit"}}))) &&
          effect.Apply(f.subject, 4) && f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == 23,
          "capture proposal");
    f.info.SetCaptureUnitType(4);
    check(effect.Remove(f.subject, 4) && !f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == 23,
          "remove writes the original type with inverted flag");
    check(effect.Initialize(f.parameters(definition())) && effect.Apply(f.owner, 4) && effect.Remove(f.owner, 4) &&
          effect.Apply(f.subject, 4) && !f.info.CanCaptureCombatUnits() && effect.Remove(f.subject, 4) &&
          f.info.CanCaptureCombatUnits() && f.info.GetCaptureUnitType() == -1, "default capture fields");
}

void rewards() {
    Fixture f;
    GameEffects::Effects::AdjustUnitPostCombatYield effect;
    auto def = definition({{"YieldType", "gold"}, {"PercentDefeatedStrength", "-2.25"},
        {"OnlyWhenDefeatedEarlierEraUnit", "true"}, {"ReligiousCombat", "1"}});
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD" && effect.SupportsRemove() &&
          effect.Initialize(f.parameters(def, {})) && !effect.Apply(f.subject, 4) && f.info.attack_yields.empty(), "missing owner");
    check(effect.Initialize(f.parameters(def)), "yield owner");
    effect.AttachModifier(4);
    effect.BeforeUpdate(4);
    check(!effect.Apply(f.owner, 4) && !effect.Apply(f.subject, 4) && !effect.Apply(f.subject, 4) &&
          f.info.attack_yields.size() == 2 && !effect.Remove(f.subject, 4), "always false after append");
    effect.AfterUpdate(4);
    effect.DetachModifier(4);
    const auto& row = f.info.GetPostCombatYields(0).at(1);
    check(row.yield == 3 && row.percent_defeated_strength == -3 && row.earlier_era_only && row.religious,
          "removal and hooks leave the ordered rewards intact");
    f.player.id = 1;
    check(effect.Initialize(f.parameters(definition())) && !effect.Apply(f.subject, 4) && f.info.defense_yields.size() == 1,
          "live owner selects defense");
    const auto& empty = f.info.GetPostCombatYields(1).front();
    check(empty.yield == -1 && !empty.percent_defeated_strength && !empty.earlier_era_only && !empty.religious,
          "missing definition still appends defaults");
}

void dispatch() {
    Fixture f;
    col::Roster players;
    Events::Objects owners{f.cities, f.yields, {}};
    f.processor.players[0].valid = true;
    f.owner = owners.MakeObject(&f.player);
    check(f.owner->GetPrimaryObject() == f.owner, "live combat player owner");
    Simulation::Congress::EmergencyStore store;
    GameCore::Game::DiplomaticRelations diplomacy{2};
    col::DiplomaticRoster groups{players, store, diplomacy};
    GameEffects::ModifierSystem system;
    GameEffects::CombatProposals proposals{&system};
    col::CombatRoster roster{groups, proposals};
    auto collection = roster.Factory(1, "COLLECTION_PLAYER_COMBAT");
    auto alliance = std::make_shared<GameEffects::Objects::Alliance>(owners, col::AllianceReference{0, 2, 4});
    auto alliance_collection = roster.Factory(9, "COLLECTION_ALLIANCE_COMBATS");
    ModifierRegistry registry;
    auto attach = [&](std::uint32_t type, std::string_view name, ModifierArguments args) {
        auto factory = f.data.Factory(type, name);
        auto def = definition(std::move(args));
        def->type = type;
        def->id = std::to_string(type);
        check(factory && factory->type == type && !factory->validate(def), "factory registration");
        check(!factory->create({}, f.owner) && factory->validate({}) != 0, "missing definition");
        const auto hash = GameCore::Utilities::MakeHash(name.data());
        registry.rows.push_back({1, hash, type});
        const bool allied = name == GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::GetTypeName();
        const auto& source = allied ? alliance_collection : collection;
        system.GetLibrary().factories[type] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
            Resolve{}, std::make_shared<CollectionFactory>(*source), std::make_shared<EffectFactory>(*factory));
        auto result = system.AttachModifier(allied ? alliance : f.owner, def, true);
        check(result.modifier && !result.code, "attached to combat collection");
    };
    check(!f.data.Factory(0, "unregistered") && collection && alliance_collection, "combat collections");
    attach(2, GameEffects::Effects::AdjustPlayerStrengthModifier::GetTypeName(), {{"Amount", "4"}, {"StackPercent", "50"}});
    attach(3, GameEffects::Effects::AdjustDefenderStrengthModifier::GetTypeName(), {{"Amount", "-2"}});
    attach(4, GameEffects::Effects::AdjustUnitCombatUnitCapture::GetTypeName(), {{"CanCapture", "1"}, {"UnitType", "recruit"}});
    attach(5, GameEffects::Effects::AdjustUnitPostCombatYield::GetTypeName(), {{"YieldType", "gold"}});
    attach(6, GameEffects::Effects::AdjustAttackerStrengthModifier::GetTypeName(), {{"Amount", "5"}});
    attach(7, GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::GetTypeName(), {{"Amount", "3"}});
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == 6, "startup registry includes all six proposal effects");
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
    Simulation::Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto unit = std::make_unique<GameCore::Definition::Unit>();
    unit->SetUnitType("recruit");
    unit->SetCollectionIndex(23);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(unit));
    auto yield = std::make_unique<GameCore::Definition::Yield>();
    yield->SetYieldType("gold");
    yield->SetCollectionIndex(3);
    const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions()).push_back(std::move(yield));
    proposal_interfaces();
    identity_strength();
    proposal_owners();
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


// XP2 test 0x2350940 AdjustPlayerStrengthModifier::PushTextArguments



// XP2 test 0x23d8630 AdjustUnitPostCombatYield::PushTextArguments
