#include "GameCore/Definition/Unit.hpp"
#include "CityProductionFixture.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameEffects/Effects/GreatPersonActions.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Training.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::GreatPeople;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture {
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameCore::Game::DiplomaticRelations relations{3};
    std::array<GameCore::Player::Diplomacy, 3> players{};
    std::array<GameCore::Player::Influence, 3> envoys{};
    std::array<DismissalCommands::Player, 3> levies{};
    Influence::EnvoyOrders orders{relations};
    CityStateAction action{objects, orders};
    ActionUnit person{0, 0, 7};

    Fixture() {
        for (int i = 0; i < 3; ++i) {
            players[i].player = i;
            relations.players[i] = &players[i];
            levies[i].level = Influence::CivilizationLevel{i != 2, i == 2};
            auto kind = i == 2 ? Influence::Kind::minor : Influence::Kind::major;
            orders.players.emplace(i, Influence::EnvoyPlayer{envoys[i], levies[i], kind});
        }
        orders.ever_alive = orders.alive = {0, 1, 2};
        relations.SetHasMet(0, 2, 1);
        person.operations.location = p->location;
        plot.owner = 2;
        gameplay.Initialize(123);
    }
};

struct Products {
    Fixture& f;
    Test::DefinitionContext catalog{f.game};
    GameEffects::Instance effects{f.objects.pool, {.objects = &f.objects}};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    Modifiers::Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), owner};
    ActionUnit& person = f.grants.State(0).units.try_emplace(7, 0, 0, 7).first->second;
    Modifiers::Object subject;

    explicit Products(Fixture& fixture) : f(fixture) {
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
        f.processor.players[0].valid = true;
        f.game.GetSignals().envoys = &f.orders;
        person.unit_services = f.grants.unit_services;
        person.operations.location = f.p->location;
        subject = f.objects.MakeObject(&person);
    }

    template<class Product>
    GameEffects::ModifierEffectReference create() {
        GameEffects::Factories::EffectFactory<Product> factory;
        auto result = factory.Create(params);
        check(result && !result->Apply(owner, 1) && !result->Remove(owner, 1), Product::GetTypeName());
        return result;
    }
};

void envoys() {
    Fixture f;
    Products live{f};
    auto perry = live.create<GameEffects::Effects::BecomeCitySuzerain>();
    auto zhou = live.create<GameEffects::Effects::GrantFreeEnvoysHere>();
    auto& unit = live.person;
    unit.operations.location = Initialization::invalid;
    check(!perry->Apply(live.subject, 1) && !zhou->Apply(live.subject, 2), "missing plot");
    unit.operations.location = f.p->location;
    for (int owner : {-1, 1}) {
        f.plot.owner = owner;
        check(!perry->Apply(live.subject, 1) && !zhou->Apply(live.subject, 2), "invalid or major target");
    }
    f.plot.owner = 2;
    for (int owner : {2, 4}) {
        unit.owner = owner;
        check(!perry->Apply(live.subject, 1) && !zhou->Apply(live.subject, 2), "minor or invalid sender");
    }
    unit.owner = 0;
    auto& minor = f.orders.players.at(2);
    live.definition->arguments = {{"Amount", "-0.00390625"}};
    check(zhou->Apply(live.subject, 2) && zhou->Initialize(live.params) &&
          zhou->Apply(live.subject, 2) && !minor.received[0], "nonpositive count succeeds");
    live.definition->arguments.front().value = "3.00390625";
    check(zhou->Initialize(live.params) && zhou->Apply(live.subject, 2) && minor.received[0] == 3 &&
          !f.envoys[0].tokens_to_give, "Zhou grants three individual free tokens");
    minor.blocked_from.set(0);
    check(zhou->Apply(live.subject, 2) && minor.received[0] == 3, "rejected tokens do not fail the effect");
    minor.blocked_from.reset();
    minor.received[1] = 5;
    int calls = 0;
    f.orders.make_peace = [&](int sender, int target, bool force) {
        check(sender == 0 && target == 2 && force && minor.received[1] == 5, "peace precedes grant and removal");
        ++calls;
    };
    check(perry->Apply(live.subject, 1) && minor.received[0] == 6 && minor.received[1] == 5,
          "default keeps other envoys");
    live.definition->arguments = {{"RemoveOthers", "true"}};
    check(perry->Initialize(live.params) && perry->Apply(live.subject, 1) && minor.received[0] == 7 &&
          !minor.received[1] && f.orders.GetSuzerain(2) == 0 && calls == 2, "Perry removes rival after grant");
    check(!zhou->Remove(live.subject, 1) && !zhou->SupportsRemove() && !perry->Remove(live.subject, 1) && !perry->SupportsRemove() &&
          minor.received[0] == 7 && !f.gameplay.GetCallCount(), "permanent envoy effects");
}

void register_modifier(GameEffects::ModifierSystem& system, const std::string& id) {
    using namespace Modifiers;
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = id;
    definition->type = 1;
    auto effect = MakeEffectFactory(1, [] { return std::make_shared<GameEffects::Effects::DoNothing>(); });
    system.GetLibrary().factories[1] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        Resolve{}, nullptr, std::make_shared<EffectFactory>(std::move(effect)));
    system.AddModifierDefinition(definition);
}

void gift() {
    Fixture f;
    GameEffects::ModifierSystem system;
    const std::string name = "GREATPERSON_CITY_STATE_ABSORB_EXPANSIONS_LOYALTY_ATTACHMENT";
    register_modifier(system, name);
    auto& old = f.cities.players[2].cities.try_emplace(42, WorkerCityID{2, 42}, f.grants.State(2).religion)
                    .first->second;
    GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier raffles;
    int calls = 0;
    const auto transfer = [&](ActionCity& city, int target, unsigned reason) -> ActionCity* {
        check(&city == &old && target == 0 && reason == 0x9368ee51u, "gift transfer arguments");
        return ++calls == 1 ? nullptr : &f.city;
    };
    check(raffles.Initialize() && !raffles.system && raffles.modifier_id.empty() &&
          !raffles.Apply(f.action, nullptr, transfer), "gift defaults and missing unit");
    f.plot.owner = 1;
    check(!raffles.Apply(f.action, &f.person, transfer), "major owner");
    f.plot.owner = 2;
    f.plot.city_id = 9;
    check(!raffles.Apply(f.action, &f.person, transfer) && !calls, "missing owning city");
    f.plot.city_id = 42;
    check(!raffles.Apply(f.action, &f.person, transfer) && calls == 1, "failed transfer");
    check(raffles.Initialize(nullptr, name) && raffles.Apply(f.action, &f.person, transfer) &&
          raffles.Initialize(&system) && raffles.Apply(f.action, &f.person, transfer) &&
          !f.city.GetModifierObject(), "transfer survives missing system or modifier");
    check(raffles.Initialize(&system, name) && raffles.Apply(f.action, &f.person, transfer) &&
          !old.GetModifierObject() && system.GetModifierOwnedByCount(name, f.city.GetModifierObject()) == 1,
          "Raffles attaches loyalty to the returned city");
    check(raffles.Initialize(&system, "missing") && raffles.Apply(f.action, &f.person, transfer) &&
          calls == 5 && !raffles.Remove() && !raffles.SupportsRemove() && !f.gameplay.GetCallCount(),
          "ignored attachment failure and permanent transfer");
}

void live_gift() {
    Fixture f;
    f.game.lists.majors = {0};
    f.game.lists.alive = f.game.lists.ever_alive = {0, 2};
    f.processor.players[0].major = true;
    f.config.slots[0].level = Initialization::major;
    f.config.slots[2].level = Simulation::Religion::minor_level;
    f.cities.center_district = 0;
    f.cities.workers = [](ActionCity& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    CityTransfer::World transfers{f.cities};
    transfers.RefreshViews();
    auto* original = f.cities.Create(2, {2, false, false, Initialization::none, 1, "Port"},
                                     f.p->location, false);
    check(original, "created minor city");
    original->identity.loyalty_q8 = 57 * 256;
    f.plot.city_id = original->GetID();
    transfers.RefreshViews();
    GameEffects::ModifierSystem system;
    register_modifier(system, "loyalty");
    GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier effect;
    check(effect.Initialize(&system, "loyalty") && effect.Apply(f.action, &f.person) &&
          f.cities.players.at(2).cities.empty() && f.game.players[0].city_order.size() == 1,
          "gift moves the city between live rosters");
    const auto& received = f.cities.players.at(0).cities.at(f.game.players[0].city_order.front());
    check(received.GetLocation() == f.p->location && received.identity.loyalty_q8 == 57 * 256 &&
          system.GetModifierOwnedByCount("loyalty", received.GetModifierObject()) == 1 &&
          !f.gameplay.GetCallCount(), "gift preserves loyalty and attaches the modifier to the new owner");
}

void configure_units(Fixture& f) {
    f.game.grants = &f.grants;
    f.processor.players[0].valid = true;
    f.game.players[0].id = 0;
    f.config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, Initialization::major};
    f.grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
    f.grants.types.resize(5);
    for (int i = 0; i < 5; ++i) {
        f.grants.types[i].hash = 0x10000 + i;
        f.grants.types[i].base_moves = 2;
    }
    f.grants.State(0).build_units = {0, 1, 2, 3, 4};
}

void by_class() {
    Fixture f;
    configure_units(f);
    auto& state = f.grants.State(0);
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 5> rows{};
    GameCore::Player::Stats stats{state.treasury, congress, {}, {}, rows};
    stats.player = &state;
    CityTraining live{f.grants, stats, 0, 42, f.city.GetLocation()};
    std::array<TrainingDefinition, 5> types{};
    PlayerUnitProduction costs;
    costs.entries.resize(5);
    UnitTraining training{types, costs, &f.city.city};
    training.creation = &live;
    f.queue.effects.units = &training;
    GameEffects::ModifierSystem system;
    const std::string name = "HANNO_FREE_UNIT_MOVEMENT_BUFF";
    register_modifier(system, name);
    GameEffects::Effects::GrantUnitByClassAndApplyAbility hanno;
    const auto city = f.objects.MakeObject(&f.city);
    check(hanno.Initialize(system) && hanno.promotion_class == -1 && hanno.modifier_id.empty() &&
          !hanno.Apply(f.objects, {}) && hanno.Apply(f.objects, city) && state.units.empty(),
          "no target fails, no available class succeeds");
    auto& admiral = state.units.try_emplace(42, 0, 0, 42).first->second;
    admiral.operations.location = f.p->location;
    const auto unit = f.objects.MakeObject(&admiral);
    check(hanno.Initialize(system, unit, 7, name) && hanno.owner == unit &&
          !hanno.Apply(f.objects, unit), "unit needs capital");
    f.game.players[0].city_order = {42};
    f.city.identity.capital = true;
    admiral.operations.location = Initialization::invalid;
    check(!hanno.Apply(f.objects, unit), "invalid unit location");
    admiral.operations.location = f.p->location;
    for (auto& row : rows) {
        row.promotion_class = 7;
        row.must_purchase = true;
    }
    rows[0].promotion_class = 6;
    rows[1].combat = 12;
    rows[1].ranged = 25;
    rows[2].combat = 20;
    rows[3].ranged = 20;
    state.build_units[4] = 1;
    ActionUnit* created = nullptr;
    live.created = [&](ActionUnit& u, unsigned id) {
        check(id == 42 && u.military_formation == 0, "standard formation from capital");
        created = &u;
    };
    check(hanno.Apply(f.objects, unit) && created && created->type == 2 &&
          created->GetLocation() == f.p->location && system.GetModifierOwnedByCount(name, created->GetModifierObject()) == 1,
          "first weakest fallback at unit location with modifier");
    rows[1].must_purchase = false;
    rows[3].must_purchase = false;
    training.city = nullptr;
    check(!hanno.Apply(f.objects, city), "creation failure");
    training.city = &f.city.city;
    check(hanno.Initialize(system, {}, 7) && !hanno.owner && hanno.Apply(f.objects, city) &&
          created->type == 1 && created->GetLocation() == f.city.GetLocation() &&
          created->GetModifierObject() && !hanno.Remove() && !hanno.SupportsRemove() &&
          !f.gameplay.GetCallCount(), "best unit at city, ignored empty attachment and permanent grant");
}

void districts() {
    Fixture f;
    configure_units(f);
    auto& state = f.grants.State(0);
    state.build_units[1] = 3;
    auto& city = f.cities.players[2].cities.try_emplace(42, WorkerCityID{2, 42}, f.grants.State(2).religion)
                     .first->second;
    GameCore::Player::Districts owner{};
    GameCore::City::Districts production{owner, f.yields, {}};
    city.queue.effects.districts = &production;
    city.districts.world = &f.cities;
    city.districts.parent = &city;
    PlotYield::DistrictState ready{1, true}, unfinished{1, false};
    DistrictWork a{ready, 40}, b{ready, 41}, c{ready, 42}, d{unfinished, 43}, e{ready, 44}, g{ready, 45};
    int damage = 0, outer = 0;
    TurnDistrict defended{2, damage, outer};
    defended.garrison_max = 200;
    b.combat = &defended;
    owner.districts = {{1, &a}, {2, &b}, {3, &c}, {4, &d}, {5, &e}, {6, &g}};
    city.districts.ids = {6, 9, 4, 3, 2, 5, 1};
    f.yields.plots.at(e.plot).wonder = 0;
    std::vector<int> events;
    auto signal = f.game.GetSignals().unit_initialized.Subscribe([&](ActionUnit* unit, const ActionCity* origin) {
        check(!origin, "district grant has no city in signal");
        events.push_back(unit ? f.map.GetPlotIndex(unit->GetLocation()) : -1);
    });
    DistrictGrant data{f.objects,
        [&](const DistrictWork& w) { return &w == &c; },
        [&](int player, ActionUnit* unit) {
            check(player == 0, "stats to activating player");
            events.push_back(unit ? 100 + unit->type : -2);
        }};
    Products live{f};
    live.effects.units()->district_grant = &data;
    auto type = std::make_unique<GameCore::Definition::Unit>();
    type->SetUnitType("UNIT_BASE");
    type->SetCollectionIndex(1);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(type));
    auto tupac = live.create<GameEffects::Effects::GrantUnitInEachDistrict>();
    live.person.operations.location = Initialization::invalid;
    check(tupac->Apply(live.subject, 1), "missing plot succeeds");
    live.person.operations.location = f.p->location;
    f.plot.city_id = UINT32_MAX;
    check(tupac->Apply(live.subject, 1), "missing city key");
    f.plot.city_id = 55;
    check(tupac->Apply(live.subject, 1) && events.empty(), "missing city");
    f.plot.city_id = 42;
    live.person.owner = 2;
    check(tupac->Apply(live.subject, 1) && events.empty(), "own city excluded");
    live.person.owner = 0;
    live.definition->arguments = {{"UnitType", "UNIT_BASE"}, {"UniqueOverride", "true"}};
    check(tupac->Initialize(live.params) && tupac->Apply(live.subject, 1) &&
          events == std::vector<int>{45, 103, 40, 103}, "ordered replacement grants, signal before stats");
    city.districts.ids = {2};
    events.clear();
    live.definition->arguments = {{"UnitType", "UNIT_BASE"}, {"IgnoreDefensible", "false"}};
    check(tupac->Initialize(live.params) && tupac->Apply(live.subject, 1) &&
          events == std::vector<int>{41, 101}, "include defensible and use base unit");
    events.clear();
    live.definition->arguments = {{"IgnoreDefensible", "false"}};
    check(tupac->Initialize(live.params) && tupac->Apply(live.subject, 1) &&
          events == std::vector<int>{-1, -2} && !tupac->Remove(live.subject, 1) && !tupac->SupportsRemove() &&
          !f.gameplay.GetCallCount(), "both calls still made on null creation");
}
} // namespace

int main() {
    try {
        envoys();
        gift();
        live_gift();
        by_class();
        districts();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x24effa0 GrantUnitByClassAndApplyAbility::GrantUnitByClassAndApplyAbility

// XP2 test 0x24fbfd0 UnitTransferCityAsGiftAndApplyModifier::UnitTransferCityAsGiftAndApplyModifier
