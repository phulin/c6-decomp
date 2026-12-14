#include "c6/great_people/great_action_effects.hpp"

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/dismissal_commands/dismissal_commands.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/diplomacy/relations.hpp"
#include "c6/training.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::great_people;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture {
    modifiers::events::Objects objects{cities, yields, {}};
    diplomacy::DiplomaticRelations relations{3};
    std::array<diplomacy::PlayerDiplomacy, 3> players{};
    std::array<influence::PlayerInfluence, 3> envoys{};
    std::array<dismissal_commands::Player, 3> levies{};
    influence::EnvoyOrders orders{relations};
    CityStateAction action{objects, orders};
    ActionUnit person{0, 0, 7};

    Fixture() {
        for (int i = 0; i < 3; ++i) {
            players[i].player = i;
            relations.players[i] = &players[i];
            levies[i].level = influence::CivilizationLevel{i != 2, i == 2};
            auto kind = i == 2 ? influence::Kind::minor : influence::Kind::major;
            orders.players.emplace(i, influence::EnvoyPlayer{envoys[i], levies[i], kind});
        }
        orders.ever_alive = orders.alive = {0, 1, 2};
        relations.SetHasMet(0, 2, 1);
        person.operations.location = p->location;
        plot.owner = 2;
        gameplay.Initialize(123);
    }
};

void envoys() {
    Fixture f;
    BecomeCitySuzerain perry;
    GrantFreeEnvoysHere zhou;
    check(perry.Initialize() && !perry.remove_others && zhou.Initialize() && !zhou.amount, "defaults");
    check(!perry.Apply(f.action, nullptr) && !zhou.Apply(f.action, nullptr), "missing unit");
    auto& unit = f.person;
    unit.operations.location = initialization::invalid;
    check(!perry.Apply(f.action, &unit) && !zhou.Apply(f.action, &unit), "missing plot");
    unit.operations.location = f.p->location;
    for (int owner : {-1, 1}) {
        f.plot.owner = owner;
        check(!perry.Apply(f.action, &unit) && !zhou.Apply(f.action, &unit), "invalid or major target");
    }
    f.plot.owner = 2;
    for (int owner : {2, 4}) {
        unit.owner = owner;
        check(!perry.Apply(f.action, &unit) && !zhou.Apply(f.action, &unit), "minor or invalid sender");
    }
    unit.owner = 0;
    auto& minor = f.orders.players.at(2);
    check(zhou.Apply(f.action, &unit) && zhou.Initialize(-1) && zhou.amount == -1 &&
          zhou.Apply(f.action, &unit) && !minor.received[0], "nonpositive count succeeds");
    check(zhou.Initialize(3 * 256 + 1) && zhou.Apply(f.action, &unit) && minor.received[0] == 3 &&
          !f.envoys[0].tokens_to_give, "Zhou grants three individual free tokens");
    minor.blocked_from.set(0);
    check(zhou.Apply(f.action, &unit) && minor.received[0] == 3, "rejected tokens do not fail the effect");
    minor.blocked_from.reset();
    minor.received[1] = 5;
    int calls = 0;
    f.orders.make_peace = [&](int sender, int target, bool force) {
        check(sender == 0 && target == 2 && force && minor.received[1] == 5, "peace precedes grant and removal");
        ++calls;
    };
    check(perry.Apply(f.action, &unit) && minor.received[0] == 6 && minor.received[1] == 5,
          "default keeps other envoys");
    check(perry.Initialize(true) && perry.Apply(f.action, &unit) && minor.received[0] == 7 &&
          !minor.received[1] && f.orders.GetSuzerain(2) == 0 && calls == 2, "Perry removes rival after grant");
    check(!zhou.Remove() && !zhou.SupportsRemove() && !perry.Remove() && !perry.SupportsRemove() &&
          minor.received[0] == 7 && !f.gameplay.GetCallCount(), "permanent envoy effects");
}

void register_modifier(modifiers::ModifierSystem& system, const std::string& id) {
    using namespace modifiers;
    auto definition = std::make_shared<SimpleModifierDefinition>();
    definition->id = id;
    definition->type = 1;
    auto effect = MakeEffectFactory(1, [] { return std::make_shared<DoNothing>(); });
    system.GetLibrary().factories[1] = std::make_shared<DynamicModifierFactory>(
        Resolve{}, nullptr, std::make_shared<EffectFactory>(std::move(effect)));
    system.AddModifierDefinition(definition);
}

void gift() {
    Fixture f;
    modifiers::ModifierSystem system;
    const std::string name = "GREATPERSON_CITY_STATE_ABSORB_EXPANSIONS_LOYALTY_ATTACHMENT";
    register_modifier(system, name);
    auto& old = f.cities.players[2].cities.try_emplace(42, WorkerCityID{2, 42}, f.grants.State(2).religion)
                    .first->second;
    UnitTransferCityAsGiftAndApplyModifier raffles;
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
    f.config.slots[0].level = initialization::major;
    f.config.slots[2].level = religion::minor_level;
    f.cities.center_district = 0;
    f.cities.workers = [](ActionCity& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    city_transfer::World transfers{f.cities};
    transfers.RefreshViews();
    auto* original = f.cities.Create(2, {2, false, false, initialization::none, 1, "Port"},
                                     f.p->location, false);
    check(original, "created minor city");
    original->identity.loyalty_q8 = 57 * 256;
    f.plot.city_id = original->GetID();
    transfers.RefreshViews();
    modifiers::ModifierSystem system;
    register_modifier(system, "loyalty");
    UnitTransferCityAsGiftAndApplyModifier effect;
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
    f.config.slots[0] = initialization::Slot{3, 1, 2, initialization::major};
    f.grants.plot = [](const auto&, const auto&) { return initialization::PlacementPlot{}; };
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
    congress::Player congress;
    std::array<stats::UnitDefinition, 5> rows{};
    stats::Stats stats{state.treasury, congress, {}, {}, rows};
    stats.player = &state;
    CityTraining live{f.grants, stats, 0, 42, f.city.GetLocation()};
    std::array<TrainingDefinition, 5> types{};
    PlayerUnitProduction costs;
    costs.entries.resize(5);
    UnitTraining training{types, costs, &f.city.city};
    training.creation = &live;
    f.queue.effects.units = &training;
    modifiers::ModifierSystem system;
    const std::string name = "HANNO_FREE_UNIT_MOVEMENT_BUFF";
    register_modifier(system, name);
    GrantUnitByClassAndApplyAbility hanno;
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
    admiral.operations.location = initialization::invalid;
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
    PlayerDistrictProduction owner{};
    DistrictProduction production{owner, f.yields, {}};
    city.queue.effects.districts = &production;
    city.districts.world = &f.cities;
    city.districts.parent = &city;
    plot_yield::DistrictState ready{1, true}, unfinished{1, false};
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
    GrantUnitInEachDistrict tupac;
    check(tupac.Initialize() && tupac.ignore_defensible && !tupac.unique_override && tupac.unit_type == -1,
          "district defaults");
    f.person.operations.location = initialization::invalid;
    check(tupac.Apply(data, f.person), "missing plot succeeds");
    f.person.operations.location = f.p->location;
    f.plot.city_id = UINT32_MAX;
    check(tupac.Apply(data, f.person), "missing city key");
    f.plot.city_id = 55;
    check(tupac.Apply(data, f.person) && events.empty(), "missing city");
    f.plot.city_id = 42;
    f.person.owner = 2;
    check(tupac.Apply(data, f.person) && events.empty(), "own city excluded");
    f.person.owner = 0;
    check(tupac.Initialize(1, true, true) && tupac.Apply(data, f.person) &&
          events == std::vector<int>{45, 103, 40, 103}, "ordered replacement grants, signal before stats");
    city.districts.ids = {2};
    events.clear();
    check(tupac.Initialize(1, false) && tupac.Apply(data, f.person) &&
          events == std::vector<int>{41, 101}, "include defensible and use base unit");
    events.clear();
    check(tupac.Initialize(-1, false) && tupac.Apply(data, f.person) &&
          events == std::vector<int>{-1, -2} && !tupac.Remove() && !tupac.SupportsRemove() &&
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

// XP2 test 0x235e720 BecomeCitySuzerain::GetTypeName
// XP2 test 0x235e730 BecomeCitySuzerain::GetTypeInfo
// XP2 test 0x2433b40 BecomeCitySuzerain::~BecomeCitySuzerain
// XP2 test 0x24d14d0 BecomeCitySuzerain::BecomeCitySuzerain

// XP2 test 0x236a990 GrantFreeEnvoysHere::GetTypeName
// XP2 test 0x236a9a0 GrantFreeEnvoysHere::GetTypeInfo
// XP2 test 0x24344b0 GrantFreeEnvoysHere::~GrantFreeEnvoysHere
// XP2 test 0x24e5ad0 GrantFreeEnvoysHere::GrantFreeEnvoysHere

// XP2 test 0x236d8e0 GrantUnitByClassAndApplyAbility::GetTypeName
// XP2 test 0x236d8f0 GrantUnitByClassAndApplyAbility::GetTypeInfo
// XP2 test 0x2434920 GrantUnitByClassAndApplyAbility::~GrantUnitByClassAndApplyAbility
// XP2 test 0x2434950 GrantUnitByClassAndApplyAbility::~GrantUnitByClassAndApplyAbility
// XP2 test 0x24effa0 GrantUnitByClassAndApplyAbility::GrantUnitByClassAndApplyAbility

// XP2 test 0x236dfa0 GrantUnitInEachDistrict::GetTypeName
// XP2 test 0x236dfb0 GrantUnitInEachDistrict::GetTypeInfo
// XP2 test 0x2434990 GrantUnitInEachDistrict::~GrantUnitInEachDistrict
// XP2 test 0x24f0a70 GrantUnitInEachDistrict::GrantUnitInEachDistrict

// XP2 test 0x2372100 UnitTransferCityAsGiftAndApplyModifier::GetTypeName
// XP2 test 0x2372110 UnitTransferCityAsGiftAndApplyModifier::GetTypeInfo
// XP2 test 0x2434e60 UnitTransferCityAsGiftAndApplyModifier::~UnitTransferCityAsGiftAndApplyModifier
// XP2 test 0x2434e90 UnitTransferCityAsGiftAndApplyModifier::~UnitTransferCityAsGiftAndApplyModifier
// XP2 test 0x24fbfd0 UnitTransferCityAsGiftAndApplyModifier::UnitTransferCityAsGiftAndApplyModifier
