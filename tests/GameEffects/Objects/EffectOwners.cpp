#include "ModifierObjectViews.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/DefaultMakeObject.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "DefinitionContext.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

#include <bit>

namespace {
void city_level() {
    OwnerFixture f;
    const auto calls = f.gameplay.calls;
    auto& city = f.city;
    city.max_unit_level = INT32_MAX;
    city.ChangeMaxUnitLevel(1);
    check(city.max_unit_level == INT32_MIN, "32-bit city field wraps");
    city.ChangeMaxUnitLevel(-1);
    check(city.max_unit_level == INT32_MAX, "negative delta wraps back");
    city.max_unit_level = 2;

    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    std::unique_ptr<Modifiers::CityEffectAdapter> level =
        std::make_unique<GameEffects::Effects::AdjustUnitMaxLevel>();
    auto& direct = *level;
    check(direct.Initialize(def) && direct.Apply(city) && city.max_unit_level == 2 &&
          direct.Remove(city) && direct.SupportsRemove(), "missing Amount defaults to zero");
    def->arguments = {{"Amount", "-1.25"}};
    check(direct.Initialize(def) && direct.Apply(city) && city.max_unit_level == 0 &&
          direct.Apply(city) && city.max_unit_level == -2 && direct.Remove(city) &&
          city.max_unit_level == 0, "arithmetic Q8 shift and unclamped stacking");

    init::MinorCivBonuses bonuses;
    Modifiers::AttachmentBindings bindings{nullptr, f.grants, bonuses, {}, {}};
    auto factory = bindings.Factory(42, "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL");
    check(factory && factory->validate(def) == 0, "city level factory");
    auto object = f.objects.MakeObject(&city);
    auto unit = f.objects.MakeObject(&f.unit);
    def->arguments = {{"Amount", "3.75"}};
    auto effect = factory->create(def, unit);
    check(effect && !effect->apply(unit, 7) && !effect->remove(unit, 7) && city.max_unit_level == 0,
          "non-city cannot receive level effect");
    check(effect->apply(object, 7) && city.max_unit_level == 3 && direct.Remove(city) &&
          city.max_unit_level == 5 && effect->remove(object, 7) && city.max_unit_level == 2,
          "independent amounts unwind on the same city");
    check(f.gameplay.calls == calls, "gameplay RNG unchanged");
}

void promotion_requirement() {
    using namespace Simulation::Requirements;
    OwnerFixture f;
    const auto calls = f.gameplay.calls;
    Test::DefinitionContext catalog;
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::UnitPromotionCollection&>(
        GameCore::Definitions::GetUnitPromotionDefinitions());
    for (const char* name : {"PROMOTION_OTHER", "PROMOTION_BATTLECRY"}) {
        auto row = std::make_unique<GameCore::Definition::UnitPromotion>();
        row->SetUnitPromotionType(name);
        row->SetCollectionIndex(rows.size());
        rows.push_back(std::move(row));
    }
    PlayerPromotions player{f.gameplay, 5, {}, {}};
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{f.unit, f.unit.health, player, ready, notify};
    f.grants.experience = [&](GameCore::Unit::Instance& unit) -> GameCore::Unit::Experience& {
        check(&unit == &f.unit, "experience of subject");
        return xp;
    };
    auto context = f.objects.MakeObject(&f.city);
    auto subject = f.objects.MakeObject(&f.unit);
    const auto& owner = dynamic_cast<const ev::UnitInterface&>(*subject);
    PlotConditions plots{f.b, {}};
    plots.unit = [&](const Object& object) { return object == subject ? owner.GetUnit() : nullptr; };
    UnitConditions conditions{plots};
    conditions.has_unit = [&](const Object& object) { return object == subject; };
    GameEffects::RequirementSystem system;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->id = "REQUIRES_BATTLECRY";
    def->type = GameCore::Utilities::MakeHash("REQUIREMENT_UNIT_HAS_PROMOTION");
    def->arguments = {{"UnitPromotionType", "PROMOTION_BATTLECRY"}};
    check(conditions.Register(system, def->type, "REQUIREMENT_UNIT_HAS_PROMOTION"), "promotion factory");
    system.AddRequirementDefinition(def);
    xp.SetPromotion(0);
    auto leaf = system.GetRequirement(context, subject, def->id);
    check(leaf && leaf->GetState() == GameEffects::RequirementState::NeverMet && !leaf->IsMet(), "different promotion");
    leaf->Activate();
    xp.SetPromotion(1);
    check(!leaf->IsActive() && leaf->GetOnStateChanged().Empty() && leaf->GetState() == GameEffects::RequirementState::NeverMet &&
          system.GetRequirement(context, subject, def->id) == leaf, "constant cached without observers");
    std::weak_ptr<GameEffects::IRequirement> old = leaf;
    leaf.reset();
    check(old.expired(), "no retained promotion listener");
    leaf = system.GetRequirement(context, subject, def->id);
    check(leaf && leaf->GetState() == GameEffects::RequirementState::AlwaysMet && leaf->IsMet(), "fresh evaluation reads live promotion");
    std::unique_ptr<GameEffects::IRequirement> requirement =
        std::make_unique<GameEffects::Requirements::UnitHasPromotion>(conditions);
    auto& direct = *requirement;
    auto other = std::make_shared<GameEffects::SimpleRequirementDefinition>(*def);
    other->inverse = true;
    check(direct.Initialize({other, context, subject}) && direct.GetState() == GameEffects::RequirementState::NeverMet,
          "inverse applied by constant base");
    other->inverse = false;
    other->arguments = {{"UnitPromotionType", "UNKNOWN"}};
    check(direct.Initialize({other, context, subject}) && !direct.IsMet(), "undefined promotion");
    other->arguments.clear();
    check(direct.Initialize({other, context, subject}) && !direct.IsMet(), "missing argument");
    check(direct.Initialize({def, subject, context}) && !direct.IsMet(), "non-unit subject");
    f.grants.State(0).units.clear();
    check(direct.Initialize({def, context, subject}) && !direct.IsMet() && leaf->IsMet(),
          "expired component cannot satisfy a new requirement");
    check(f.gameplay.calls == calls, "gameplay RNG unchanged");
}

void player_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    const auto* player = &f.game.players[0];
    auto primary = o.MakeObject(player);
    check(primary == player->GetModifierObject() && primary == o.MakeObject(player), "player cache");
    for (auto source : {ev::Source::civic, ev::Source::policy, ev::Source::government, ev::Source::technology})
        o.rules[{source, 9}] = {0x80000001, {}};
    auto civic = o.MakeCivic(player, 9);
    auto government = o.MakeGovernment(player, 9);
    auto policy = o.MakePolicy(player, 9);
    auto tech = o.MakeTechnology(player, 9);
    check(civic && government && policy && tech && civic != government && government != policy &&
          policy != tech && !o.MakeCivic(player, -1), "distinct subtypes and invalid lookup");
    auto& owner = dynamic_cast<GameEffects::Objects::Player&>(*civic);
    check(owner.GetPlayer() == player && int(owner.GetPlayerId()) == 0 && owner.subtype == 1 &&
          owner.hash == 0x80000001 && owner.GetTypeId().bytes[0] == 0x36 &&
          civic->GetPrimaryObject() == primary && o.MakeObject(player, 1, owner.hash) == civic,
          "player identity and primary object");
    f.processor.players[0].valid = false;
    check(!owner.GetPlayer() && !owner.GetPrimaryObject() &&
          !o.MakeObject(static_cast<const ev::Player*>(nullptr)), "invalid player");
}

void object_lifetimes() {
    OwnerFixture f;
    int notifications = 0;
    auto bind = [&](GameEffects::Objects::ModifierObject& object) {
        object.MarkAsOwner(11);
        object.MarkAsAffected("EFFECT", 12);
        auto token = std::make_shared<int>(0);
        object.GetOnDestroyed().Subscribe([token, &notifications](const auto&) { ++notifications; });
        return std::weak_ptr(token);
    };
    auto city = std::make_unique<GameEffects::Objects::City>(f.objects, &f.city, 0, 0);
    const auto city_token = bind(*city);
    std::unique_ptr<GameEffects::IModifierObject> base = std::move(city);
    check(!city_token.expired(), "city wrapper holds its subscription");
    base.reset();
    check(city_token.expired() && !notifications && f.objects.MakeObject(&f.city),
          "virtual delete releases subscribers without emitting or deleting the city");

    auto unit = std::make_shared<GameEffects::Objects::Unit>(f.objects, &f.unit, 0, 0);
    const auto unit_token = bind(*unit);
    std::shared_ptr<GameEffects::IModifierObject> last = unit;
    std::weak_ptr<GameEffects::IModifierObject> weak = unit;
    unit.reset();
    check(!unit_token.expired() && !weak.expired(), "shared interface retains wrapper");
    last.reset();
    check(unit_token.expired() && weak.expired() && !notifications && f.objects.MakeObject(&f.unit),
          "last strong owner destroys the wrapper before control block release");
}

void component_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    auto city = o.MakeObject(&f.city);
    auto& city_owner = dynamic_cast<GameEffects::Objects::City&>(*city);
    check(city_owner.GetCityComponentId() == f.city.GetComponentID() &&
          city_owner.GetCity() == &f.city && city_owner.GetPrimaryObject() == city &&
          city == f.city.GetModifierObject() && o.MakeObject(&f.city, 0, 0) == city &&
          !o.MakeObject(&f.city, 1, 3) && city_owner.GetTypeId().bytes[0] == 0x84, "city identity");
    o.rules[{ev::Source::building, 10}] = {333, {}};
    auto building = o.MakeBuilding(f.district.native, 10);
    auto& district = dynamic_cast<GameEffects::Objects::District&>(*building);
    auto parent = o.MakeObject(f.district.native);
    check(district.GetCityComponentId() == f.city.GetComponentID() &&
          district.GetCity() == &f.city && district.GetDistrict() == f.district.native &&
          district.GetPrimaryObject() == parent && district.GetTypeId().bytes[0] == 0x11 &&
          o.MakeObject(f.district.native, 1, 333) == building && parent != building, "district and building");
    auto unit = o.MakeObject(&f.unit);
    o.rules[{ev::Source::ability, 8}] = {11, {}};
    o.rules[{ev::Source::promotion, 3}] = {11, {}};
    auto ability = o.MakeAbility(&f.unit, 8);
    auto& owner = dynamic_cast<GameEffects::Objects::Unit&>(*ability);
    check(ability == o.MakePromotion(&f.unit, 3) && int(owner.GetPlayerId()) == 0 &&
          owner.GetUnitComponentId() == UnitLifetime::GetComponentID(f.unit) &&
          owner.GetUnit() == &f.unit && owner.GetPrimaryObject() == unit &&
          unit == o.MakeObject(&f.unit, 0, 0) && owner.GetTypeId().bytes[0] == 0xa3,
          "unit promotion and ability share a subtype");
    check(f.unit.GetModifierObject() == unit, "cached on unit");
    f.unit.SetModifierObject({});
    check(!f.unit.GetModifierObject() && o.MakeObject(&f.unit) == unit, "clear and reshare");
    f.grants.State(0).units.clear();
    f.district.id = 78;
    check(!owner.GetUnit() && !owner.GetPrimaryObject() && !district.GetCity() &&
          district.GetCityComponentId().IsInvalid(), "removed components");
}

void player_improvement() {
    using namespace Simulation::Requirements;
    OwnerFixture f;
    auto context = f.objects.MakeObject(&f.game.players[0]);
    auto subject = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    const std::string types[]{"IMPROVEMENT_FARM", "IMPROVEMENT_MAHAVIHARA"};
    ImprovementConditions data{f.build, types, [&](const Object& object) {
        return object == context ? context : nullptr;
    }};
    GameEffects::RequirementSystem system;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->id = "REQUIRES_PLAYER_HAS_MAHAVIHARA";
    def->type = GameCore::Utilities::MakeHash(GameEffects::Requirements::PlayerHasImprovement::GetTypeName().data());
    def->arguments.emplace_back("ImprovementType", "IMPROVEMENT_MAHAVIHARA");
    data.Register(system, def->type);
    system.AddRequirementDefinition(def);
    auto& signals = f.game.GetSignals();
    signals.build = &f.build;
    f.cities.plots[f.p.index].improvement_owner = -1;
    auto leaf = std::dynamic_pointer_cast<GameEffects::Requirements::PlayerHasImprovement>(system.GetRequirement(context, subject, def->id));
    check(leaf && leaf->Test() == GameEffects::RequirementState::NotMet && leaf->OnInitialize({def, context, subject}),
          "registered requirement starts without a Mahavihara and tolerates rebinding");
    int changes = 0;
    leaf->GetOnStateChanged().Subscribe([&](const auto* source, GameEffects::RequirementState old, GameEffects::RequirementState current) {
        check(source == leaf.get() && old != current, "state change notification");
        ++changes;
    });
    f.build.SetImprovementType(&f.p, GameCore::ImprovementInitializationParameters(1));
    check(leaf->GetState() == GameEffects::RequirementState::Met && changes == 1, "builder dispatches construction");
    f.tile.pillaged = true;
    signals.improvement_pillaged.Emit(&f.p, 0);
    check(leaf->GetState() == GameEffects::RequirementState::Met && leaf->Test() == GameEffects::RequirementState::NotMet && changes == 1, "unrelated type ignored");
    signals.improvement_pillaged.Emit(&f.p, 1);
    check(leaf->GetState() == GameEffects::RequirementState::NotMet && changes == 2, "pillaged Mahavihara excluded");
    f.tile.pillaged = false;
    signals.improvement_repaired.Emit(&f.p, 1);
    check(leaf->GetState() == GameEffects::RequirementState::Met && changes == 3, "repair reevaluates");
    f.processor.players[0].valid = false;
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "context no longer resolves to a player");
    f.processor.players[0].valid = true;
    f.tile.owner = 2;
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "foreign Mahavihara excluded");
    f.tile.owner = 0;
    f.build.SetImprovementType(&f.p, GameCore::ImprovementInitializationParameters(-1));
    check(leaf->GetState() == GameEffects::RequirementState::Met && leaf->Test() == GameEffects::RequirementState::NotMet, "destruction ignores old type");
    signals.improvement_destroyed.Emit(&f.p, 1, 0, true);
    check(leaf->GetState() == GameEffects::RequirementState::NotMet && changes == 4, "destruction compares previous owner as type");
    f.tile.improvement = 1;
    leaf->OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference(f.cities, &f.p, 1, 9));
    check(leaf->GetState() == GameEffects::RequirementState::Met && changes == 5, "type matches regardless of improvement owner");
    def->arguments.clear();
    check(leaf->OnInitialize({def, context, subject}) && leaf->Test() == GameEffects::RequirementState::NotMet,
          "missing type resolves to the no-improvement index");
    f.tile.improvement = -1;
    check(leaf->Test() == GameEffects::RequirementState::Met, "no-improvement index matches an unimproved owned plot");
    leaf.reset();
    check(signals.improvement_constructed.Empty() && signals.improvement_destroyed.Empty() &&
          signals.improvement_pillaged.Empty() && signals.improvement_repaired.Empty() && !f.gameplay.calls,
          "all listeners disconnected without RNG");
}

void object_names_and_order() {
    OwnerFixture f;
    auto& o = f.objects;
    Test::DefinitionContext catalog(f.game);
    namespace def = GameCore::Definition;
    auto& rows = *(catalog.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto& p = f.game.players[0];
    for (int i : {0, 1}) {
        f.processor.players[i].valid = true;
        f.game.players[i].id = i;
        f.game.players[i].game = &f.game;
        f.game.player_to_index[i] = i;
        f.config.slots[i].status = 1;
        f.config.slots[i].display_name = i ? "Second" : "First";
    }
    f.city.name = "Origin";
    const auto player = o.MakeObject(&p);
    const auto city = o.MakeObject(&f.city);
    const auto district = o.MakeObject(f.district.native);
    const auto unit = o.MakeObject(&f.unit);
    const auto belief = o.MakeObject(0, 2, 3);
    GameEffects::ImprovementReference key(f.cities, &f.p, 0);
    const auto improvement = ev::MakeObject(o, key);
    const auto team = ev::MakeObject(o, 7);
    const auto game = ev::MakeGameObject(o, 3, -42);
    const auto congress = ev::MakeCongressObject(o);
    using Alliance = Modifiers::Collections::AllianceReference;
    const auto alliance = ev::MakeObject(o, Alliance{1, 0, 4});
    Congress::EmergencyStore store;
    const auto emergency = ev::MakeObject(o, store, {f.mapInstance}, {0, 1, 2});
    GameCore::Trade::Manager manager(f.map);
    const GameCore::Player::CityID from(GameCore::PlayerTypes(0), f.key.id);
    const GameCore::Player::CityID to(GameCore::PlayerTypes(1), 7);
    ev::ObjectScope scope(o, manager);
    const auto route = scope.Make<GameEffects::Objects::TradeRoute>(from, to);
    const auto preview = scope.Make<GameEffects::Objects::PotentialTradeRoute>(from, to);

    struct Configuration : GameCore::Context::Globals {
        using Globals::ms_pkConfiguration;
    };
    auto* previous = std::exchange(Configuration::ms_pkConfiguration, &f.config);
    const auto label = f.config.GetTeamName(GameCore::TeamTypes(7));
    check(label.arguments.size() == 1 && label.arguments[0].integer == 7 &&
          team->GetName() == "LOC_TEAM_GENERIC_NAME" &&
          ev::MakeObject(o, -1)->GetName() == "LOC_TEAM_UNKNOWN_NAME" &&
          f.config.GetTeamName(GameCore::TeamTypes(-1)).arguments.empty(), "team label keys and signed argument");
    Configuration::ms_pkConfiguration = previous;

    check(player->GetName() == "First" && city->GetName() == "Origin" &&
          unit->GetName() == "Unknown Unit" && district->GetName() == "Unknown Unit" &&
          belief->GetName() == "Unknown Belief" && improvement->GetName() == "Unknown Improvement",
          "missing rows use distinct native labels, including the district instance fallback");
    check(alliance->GetName() == "First, Second" && emergency->GetName() == "Emergency Targeting First" &&
          game->GetName() == "Game" && congress->GetName() == "World Congress", "player names and literal names");
    check(route->GetName() == "Unknown Trade Route" && preview->GetName() == "Unknown Potential Trade Route",
          "missing destination");
    const WorkerCityID target{1, 7};
    auto& destination = f.cities.players[1].cities.try_emplace(target.id, target, f.religion).first->second;
    destination.name = "Port";
    const auto saved = route->GetName();
    destination.name = "Harbor";
    check(saved == "Origin, Port TradeRoute" && preview->GetName() == "Origin, Harbor Potential TradeRoute" &&
          route->GetName() == "Origin, Harbor TradeRoute", "names are owned copies of live endpoints");

    py::Player mapped;
    f.game.map_instance = &f.mapInstance;
    f.yields.players.slots[0] = {0, &mapped};
    f.yields.players.slots[1] = {1, &mapped};
    check(route->GetName() == "Origin, Harbor TradeRoute", "map manager resolves both cities");
    f.yields.players.slots[1].mapping = -1;
    check(route->GetName() == "Unknown Trade Route" && preview->GetName() == "Unknown Potential Trade Route",
          "live map rejects an unmapped endpoint even if a city is cached");

    auto add = []<class Row>(const auto& collection, unsigned index, const char* name) {
        auto& list = const_cast<std::remove_cvref_t<decltype(collection)>&>(collection);
        while (list.size() <= index) {
            auto row = std::make_unique<Row>();
            row->SetName(name);
            list.push_back(std::move(row));
        }
    };
    add.operator()<def::Belief>(rows.GetBeliefDefinitions(), 0, "LOC_BELIEF");
    add.operator()<def::Improvement>(rows.GetImprovementDefinitions(), 0, "LOC_IMPROVEMENT");
    add.operator()<def::District>(rows.GetDistrictDefinitions(), 5, "LOC_DISTRICT");
    add.operator()<def::Unit>(rows.GetUnitDefinitions(), 3, "LOC_UNIT");
    check(district->GetName() == "LOC_DISTRICT" && belief->GetName() == "LOC_BELIEF" &&
          improvement->GetName() == "LOC_IMPROVEMENT" && unit->GetName() == "LOC_UNIT", "read current definition rows");
    const auto* view = dynamic_cast<const GameEffects::IImprovementInterface*>(improvement.get());
    check(view && view->GetImprovement() == GameCore::ImprovementTypes(0), "native improvement interface");

    using Object = Modifiers::Object;
    const std::pair<Object, const char*> owners[] = {
        {player, "PLAYER"}, {city, "CITY"}, {unit, "UNIT"}, {district, "DISTRICT"},
        {belief, "BELIEF"}, {improvement, "IMPROVEMENT"}, {team, "TEAM"}, {game, "GAME"},
        {congress, "CONGRESS"}, {alliance, "ALLIANCE"}, {emergency, "EMERGENCY"},
        {route, "TRADEROUTE"}, {preview, "POTENTIAL_TRADEROUTE"}
    };
    GameEffects::Modifiers::DynamicModifierComparator less;
    for (const auto& [lhs, name] : owners) {
        check(lhs->GetTypeName() == std::string("LOC_MODIFIER_OBJECT_") + name, "type key through pooled owner");
        check(less(Object{}, lhs) && !less(lhs, Object{}) && !less(lhs, lhs), "null and self order");
        for (const auto& [rhs, unused] : owners)
            check(less(lhs, rhs) == (rhs->GetTypeId() < lhs->GetTypeId()), "right-hand GUID first");
    }
    auto signed_subvalue = [&](auto* instance) {
        auto zero = o.MakeObject(instance, 0, 0);
        auto negative = o.MakeObject(instance, 0, 0x80000000u);
        auto earlier = o.MakeObject(instance, -1, 1);
        check(less(negative, zero) && !less(zero, negative) && less(earlier, negative),
              "signed subtype then signed hash, independent of pool IDs");
    };
    signed_subvalue(&p);
    signed_subvalue(&f.city);
    signed_subvalue(f.district.native);
    signed_subvalue(&f.unit);
    check(less(team, ev::MakeObject(o, 8)) && less(game, ev::MakeGameObject(o, 3, 0)) &&
          less(belief, o.MakeObject(0, 2, 4)) && less(o.MakeObject(0, 1, 5), belief) &&
          less(alliance, ev::MakeObject(o, Alliance{0, 1, 5})) &&
          less(emergency, ev::MakeObject(o, store, {f.mapInstance}, {0, 1, 3})), "ordered identity fields");
    const GameCore::Player::CityID later(GameCore::PlayerTypes(1), 8);
    check(less(route, scope.Make<GameEffects::Objects::TradeRoute>(from, later)) &&
          less(preview, scope.Make<GameEffects::Objects::PotentialTradeRoute>(from, later)) &&
          less(scope.Make<GameEffects::Objects::TradeRoute>(to, from), route), "packed city ID precedes owner");
    GameEffects::ImprovementReference copy(key);
    ++copy.owner;
    check(key < copy && !(copy < key) && less(improvement, ev::MakeObject(o, copy)), "copied owner breaks tie");
    copy.city.SetID(key.city.GetID() + 1);
    copy.owner = -1;
    check(key < copy, "city precedes owner");
    copy.type = -1;
    check(copy < key, "type precedes city");
    ++copy.plot;
    check(key < copy, "plot precedes type");
    f.game.player_to_index[0] = -1;
    check(city->GetName() == "Unknown City" && unit->GetName() == "Unknown Unit" &&
          district->GetName() == "Unknown District" && alliance->GetName() == "Unknown Alliance" &&
          emergency->GetName() == "Unknown Emergency", "removed owner stops live lookups");
}

void other_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    const GameCore::ImprovementInitializationParameters type_only(4);
    check(int(type_only.m_eType) == 4 && int(type_only.m_eBuilder) == -1 && int(type_only.m_eDirection) == -1 && !type_only.m_bFromCityTransfer,
          "type-only improvement parameters");
    GameEffects::ImprovementReference empty;
    GameEffects::ImprovementReference live(f.cities, &f.p, 4), previous(f.cities, &f.p, 4, 9);
    check(empty.plot == -1 && empty.owner == -1 && empty.type == -1 && empty.city.IsInvalid() &&
          live.city == f.city.GetComponentID() && live.plot == f.p.index && live.owner == 3 &&
          previous.owner == 9 && !(live == previous), "improvement snapshot and explicit owner");
    check(GameEffects::ImprovementReference::Create(f.cities, &f.p, {4, 9, 1, true}) == live &&
          GameEffects::ImprovementReference::Create(f.cities, nullptr, type_only).owner == -1,
          "creation reads live ownership and only takes type from parameters");
    GameEffects::Objects::Improvement a(o, live), b(o, live), c(o, previous);
    check(a.GetCityComponentId() == live.city && a.Equal(b) && !a.Equal(c) && a.GetTypeId().bytes[0] == 0x3a, "improvement identity");
    auto belief = o.MakeObject(4, 3, 2);
    check(belief == o.MakeObject(4, 3, 2) && belief != o.MakeObject(4, 3, 1) &&
          belief->GetTypeId().bytes[0] == 0x4e && !a.Equal(*belief), "belief identity");
    GameEffects::Objects::Team team(o, 9), same(o, 9), different(o, 8);
    check(team.GetTeam() == GameCore::TeamTypes(9) && !team.IsTemporary() && team.GetTypeId().bytes[0] == 0x69 &&
          team.Equal(same) && !team.Equal(different) && !team.Equal(a), "team identity");
}

void live_owners() {
    OwnerFixture f;
    auto& o = f.objects;
    f.config.slots[0].team = 7;
    auto& members = f.game.EditTeamPlayers(GameCore::TeamTypes(7));
    members = {&f.game.players[0]};
    f.city.identity.location = f.unit.operations.location = f.p.location;

    GameEffects::Objects::Player player(o, &f.game.players[0], 0, 0);
    GameEffects::Objects::City city(o, &f.city, 0, 0);
    GameEffects::Objects::Unit unit(o, &f.unit, 0, 0);
    GameEffects::Objects::District district(o, f.district.native, 0, 0);
    GameEffects::Objects::Team team(o, 7);
    ev::BeliefReference value{12, {1, 19}};
    GameEffects::Objects::Belief belief(o, value);
    value.second = {4, 2};
    check(belief.GetBelief() == GameEffects::BeliefReference{GameCore::BeliefTypes(12), {GameCore::PlayerTypes(1), GameCore::ReligionTypes(19)}} &&
          belief.GetReligion() == GameEffects::ReligionReference{GameCore::PlayerTypes(1), GameCore::ReligionTypes(19)} &&
          Simulation::Test::UsesCurrentGame(belief) && belief.GetInitializer() == &f.game, "belief copies religion key");

    auto foreign = f.city.GetComponentID();
    foreign.SetOwner(GameCore::PlayerTypes(8));
    GameEffects::ImprovementReference snapshot(f.cities, foreign, &f.p, 4);
    check(snapshot.city == foreign && snapshot.owner == 3 && snapshot.plot == f.p.index &&
          snapshot.type == 4, "explicit city and plot owner");
    snapshot.owner = 0;
    GameEffects::Objects::Improvement improvement(o, snapshot);
    snapshot.owner = 8;
    check(improvement.GetCityComponentId() == foreign && improvement.GetCity() == &f.city &&
          improvement.EditCity() == &f.city, "city search uses saved improvement owner and city ID");
    check(city.EditCity() == &f.city && unit.EditUnit() == &f.unit &&
          district.EditDistrict() == f.district.native && district.EditCity() == &f.city, "mutable owners");

    auto owner = [&](auto& subject) {
        check(Simulation::Test::UsesCurrentGame(subject) && subject.GetInitializer() == &f.game &&
              int(subject.GetPlayerId()) == 0 && subject.GetPlayer() == &f.game.players[0] &&
              subject.EditPlayer() == &f.game.players[0] && subject.GetTeam() == GameCore::TeamTypes(7) &&
              subject.GetTeamPlayers() == &members, "owner and team roster");
    };
    owner(player);
    owner(unit);
    owner(city);
    owner(district);
    owner(improvement);
    owner(team);

    auto& terrain = f.mapInstance;
    check(!unit.GetPlot(), "geometry alone has no terrain instance");
    f.game.map_instance = &terrain;
    auto plot = [&](auto& subject, const GameCore::Map::IInstance::Plot* expected) {
        check(subject.GetPlot() == (expected ? terrain.BorrowPlot(expected->index) : nullptr) &&
              subject.GeometryPlot() == expected && subject.GetPlotIndex() == (expected ? expected->index : -1) &&
              subject.GetPlotLocation() == (expected ? expected->location : PlotCoord::Default()), "plot lookup");
    };
    plot(city, &f.p);
    plot(unit, &f.p);
    plot(district, &f.p);
    plot(improvement, &f.p);
    const auto* next = f.map.GetPlot(2, 4);
    f.unit.operations.location = next->location;
    plot(unit, next);
    GameEffects::ImprovementReference missing(f.cities, foreign, nullptr, 9);
    GameEffects::Objects::Improvement detached(o, missing);
    check(missing.owner == 8 && missing.city == foreign && missing.type == 9 &&
          !detached.GetCity() && !detached.EditCity(), "null plot falls back to city owner");
    plot(detached, nullptr);

    f.game.players[1].id = 1;
    f.processor.players[1].valid = true;
    f.config.slots[1].team = 7;
    f.game.lists.ever_alive = {1, 0};
    check(int(team.GetPlayerId()) == 1 && team.GetPlayer() == &f.game.players[1] &&
          team.EditPlayer() == team.GetPlayer() && team.GetTeamPlayers() == &members,
          "team representative follows historical player order");
    f.config.slots[1].team = 8;
    check(int(team.GetPlayerId()) == 0, "skip nonmembers");
    f.game.lists.ever_alive.clear();
    check(int(team.GetPlayerId()) == -1 && !team.GetPlayer() && !team.EditPlayer(), "no representative");

    f.game.player_to_index[0] = -1;
    auto invalid = [](auto& subject) {
        check(!subject.GetPlayer() && !subject.EditPlayer() && subject.GetTeam() == GameCore::TeamTypes(-1) &&
              !subject.GetTeamPlayers(), "unmapped player");
    };
    invalid(player);
    invalid(unit);
    invalid(city);
    invalid(district);
    invalid(improvement);
    check(!unit.EditUnit() && !city.EditCity() && !district.EditDistrict() && !district.EditCity() &&
          !improvement.GetCity() && !improvement.EditCity(), "unmapped component lookup");
    plot(unit, nullptr);
    plot(city, nullptr);
    plot(district, nullptr);
    plot(improvement, &f.p);
    f.game.map_instance = nullptr;
    check(!improvement.GetPlot(), "terrain binding released");
}

void interface_queries() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    GameEffects::Objects::Player player(f.objects, &f.game.players[0], 3, 0xfffffffe);
    GameEffects::Objects::District district(f.objects, f.district.native, 3, 0xfffffffe);
    GameEffects::Objects::Unit unit(f.objects, &f.unit, 3, 0xfffffffe);
    GameEffects::Objects::City city(f.objects, &f.city, 3, 0xfffffffe);
    GameEffects::Objects::Team team(f.objects, 7);
    GameEffects::Objects::Belief belief(f.objects, {12, {1, 19}});
    GameEffects::ImprovementReference snapshot(f.cities, f.city.GetComponentID(), &f.p, 4);
    snapshot.owner = 0;
    GameEffects::Objects::Improvement improvement(f.objects, snapshot);
    auto id = [](std::uint64_t lo, std::uint64_t hi) {
        return std::bit_cast<Modifiers::ObjectTypeId>(std::array{lo, hi});
    };
    const auto city_id = id(0x42451e7fde7bb784, 0x64cbf0027251d595);
    const auto district_id = id(0x461ea2693572089e, 0x4b04cdf63e801bbd);
    const auto player_id = id(0x44aef4223bca4c49, 0x3afdce3e7b85108a);
    const auto plot_id = id(0x43af121db653a88b, 0x849fd3a2ad2e1789);
    const auto team_id = id(0x4f447dba211ebd46, 0x69d500c7e42cd883);
    const auto game_id = id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5);
    std::vector<const GameEffects::Objects::ModifierObject*> reports;
    f.objects.unsupported_interface = [&](const auto& object, auto type) {
        check(type == GameEffects::IUnitInterface::GetInterfaceTypeId() || type == district_id || type == player_id || type == city_id || type == district.GetTypeId(), "unsupported interface ID");
        reports.push_back(&object);
    };
    static_assert(sizeof(GameEffects::ICityInterface) == 8 && sizeof(GameEffects::IPlayerInterface) == 8);
    static_assert(sizeof(GameEffects::IUnitInterface) == 8);
    static_assert(sizeof(GameEffects::IDistrictInterface) == 8);
    GameEffects::IModifierObject& district_source = district;
    GameEffects::IModifierObject& no_district = player;
    auto* editable = district_source.QueryInterface<GameEffects::IDistrictInterface>();
    check(editable && district_source.TryQueryInterface<GameEffects::IDistrictInterface>() == editable &&
          editable->GetDistrict() == f.district.native && editable->EditDistrict() == f.district.native &&
          editable->GetDistrictComponentId() == f.district.GetComponentID(f.yields), "live district interface");
    check(!no_district.TryQueryInterface<GameEffects::IDistrictInterface>() && reports.empty() &&
          !no_district.QueryInterface<GameEffects::IDistrictInterface>() && reports.size() == 1 &&
          reports.front() == &player, "only required district queries report");
    reports.clear();
    GameEffects::IModifierObject& unit_source = unit;
    GameEffects::IModifierObject& no_unit = player;
    check(unit_source.TryQueryInterface<GameEffects::IUnitInterface>() == static_cast<GameEffects::IUnitInterface*>(&unit) &&
          unit_source.QueryInterface<GameEffects::IUnitInterface>()->EditUnit() == &f.unit, "editable unit interface");
    check(!no_unit.TryQueryInterface<GameEffects::IUnitInterface>() && reports.empty() &&
          !no_unit.QueryInterface<GameEffects::IUnitInterface>() && reports.size() == 1 &&
          reports.front() == &player, "only required unit queries report");
    reports.clear();
    GameEffects::IModifierObject& city_source = city;
    GameEffects::IModifierObject& no_city = player;
    check(city_source.TryQueryInterface<GameEffects::ICityInterface>() == static_cast<GameEffects::ICityInterface*>(&city) &&
          city_source.QueryInterface<GameEffects::ICityInterface>()->EditCity() == &f.city,
          "typed city queries resolve the live component");
    check(!no_city.TryQueryInterface<GameEffects::ICityInterface>() && reports.empty() &&
          !no_city.QueryInterface<GameEffects::ICityInterface>() && reports.size() == 1 &&
          reports.front() == &player, "only the required city query reports failure");
    reports.clear();
    GameEffects::IModifierObject& source = player;
    GameEffects::IModifierObject& unsupported = belief;
    check(source.QueryInterface<GameEffects::IPlayerInterface>() == static_cast<ev::PlayerInterface*>(&player) &&
          source.TryQueryInterface<GameEffects::IPlayerInterface>()->EditPlayer() == &f.game.players[0],
          "typed queries return the player subobject");
    check(!unsupported.TryQueryInterface<GameEffects::IPlayerInterface>() && reports.empty() &&
          !unsupported.QueryInterface<GameEffects::IPlayerInterface>() && reports.size() == 1 &&
          reports.front() == &belief, "only the required query reports an unsupported interface");
    reports.clear();
    auto shared = [&](auto& subject) {
        check(subject.QueryInterface(player_id, true) == static_cast<ev::PlayerInterface*>(&subject) &&
              subject.QueryInterface(team_id, true) == static_cast<GameEffects::ITeamInterface*>(&subject) &&
              subject.QueryInterface(game_id, true) == static_cast<GameEffects::IGameInterface*>(&subject),
              "player, team and game views");
    };
    check(belief.QueryInterface(id(0x447d2b48dc58ee60, 0x69a17ca623e6dfb9), true) ==
          static_cast<GameEffects::IBeliefInterface*>(&belief), "Belief Belief");
    check(belief.QueryInterface(id(0x45a4e3945fc363c4, 0x98a208353ded3fa4), true) ==
          static_cast<GameEffects::IReligionInterface*>(&belief), "Belief Religion");
    check(belief.QueryInterface(id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5), true) ==
          static_cast<GameEffects::IGameInterface*>(&belief), "Belief Game");
    check(!belief.QueryInterface(belief.GetTypeId(), false), "Belief unsupported");
    check(belief.IsTemporary() == false, "Belief IsTemporary");
    check(city.QueryInterface(id(0x42451e7fde7bb784, 0x64cbf0027251d595), true) ==
          static_cast<ev::CityInterface*>(&city), "City City");
    check(city.QueryInterface(id(0x44aef4223bca4c49, 0x3afdce3e7b85108a), true) ==
          static_cast<ev::PlayerInterface*>(&city), "City Player");
    check(city.QueryInterface(id(0x43af121db653a88b, 0x849fd3a2ad2e1789), true) ==
          static_cast<GameEffects::IPlotInterface*>(&city), "City Plot");
    check(city.QueryInterface(id(0x4f447dba211ebd46, 0x69d500c7e42cd883), true) ==
          static_cast<GameEffects::ITeamInterface*>(&city), "City Team");
    check(city.QueryInterface(id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5), true) ==
          static_cast<GameEffects::IGameInterface*>(&city), "City Game");
    check(!city.QueryInterface(city.GetTypeId(), false), "City unsupported");
    check(city.IsTemporary() == false, "City IsTemporary");
    check(city.GetCitySubType() == 3, "City GetCitySubType");
    check(city.GetCitySubValue() == -2, "City GetCitySubValue");
    check(city.IsFixedLocation() == true, "City IsFixedLocation");
    check(district.IsTemporary() == false, "District IsTemporary");
    check(district.GetDistrictSubType() == 3, "District GetDistrictSubType");
    check(district.GetDistrictSubValue() == -2, "District GetDistrictSubValue");
    check(district.GetDistrictComponentId() == f.district.GetComponentID(f.yields), "District GetDistrictComponentId");
    check(district.IsFixedLocation() == true, "District IsFixedLocation");
    check(improvement.QueryInterface(id(0x4b5d70aab9ce0f3a, 0xd61d859616313080), true) ==
          static_cast<ev::ImprovementInterface*>(&improvement), "Improvement Improvement");
    check(improvement.QueryInterface(id(0x43af121db653a88b, 0x849fd3a2ad2e1789), true) ==
          static_cast<GameEffects::IPlotInterface*>(&improvement), "Improvement Plot");
    check(improvement.QueryInterface(id(0x42451e7fde7bb784, 0x64cbf0027251d595), true) ==
          static_cast<ev::CityInterface*>(&improvement), "Improvement City");
    check(improvement.QueryInterface(id(0x44aef4223bca4c49, 0x3afdce3e7b85108a), true) ==
          static_cast<ev::PlayerInterface*>(&improvement), "Improvement Player");
    check(improvement.QueryInterface(id(0x4f447dba211ebd46, 0x69d500c7e42cd883), true) ==
          static_cast<GameEffects::ITeamInterface*>(&improvement), "Improvement Team");
    check(improvement.QueryInterface(id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5), true) ==
          static_cast<GameEffects::IGameInterface*>(&improvement), "Improvement Game");
    check(!improvement.QueryInterface(improvement.GetTypeId(), false), "Improvement unsupported");
    check(improvement.IsTemporary() == false, "Improvement IsTemporary");
    check(improvement.GetImprovement() == GameCore::ImprovementTypes(4), "Improvement GetImprovement");
    check(improvement.IsFixedLocation() == true, "Improvement IsFixedLocation");
    check(player.IsTemporary() == false, "Player IsTemporary");
    check(player.GetPlayerSubType() == 3, "Player GetPlayerSubType");
    check(player.GetPlayerSubValue() == -2, "Player GetPlayerSubValue");
    check(team.QueryInterface(id(0x4f447dba211ebd46, 0x69d500c7e42cd883), true) ==
          static_cast<GameEffects::ITeamInterface*>(&team), "Team Team");
    check(team.QueryInterface(id(0x44aef4223bca4c49, 0x3afdce3e7b85108a), true) ==
          static_cast<ev::PlayerInterface*>(&team), "Team Player");
    check(team.QueryInterface(id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5), true) ==
          static_cast<GameEffects::IGameInterface*>(&team), "Team Game");
    check(!team.QueryInterface(team.GetTypeId(), false), "Team unsupported");
    check(unit.QueryInterface(id(0x4fa50054b3df7354, 0x9fda04774c322394), true) ==
          static_cast<ev::UnitInterface*>(&unit), "Unit Unit");
    check(unit.QueryInterface(id(0x44aef4223bca4c49, 0x3afdce3e7b85108a), true) ==
          static_cast<ev::PlayerInterface*>(&unit), "Unit Player");
    check(unit.QueryInterface(id(0x43af121db653a88b, 0x849fd3a2ad2e1789), true) ==
          static_cast<GameEffects::IPlotInterface*>(&unit), "Unit Plot");
    check(unit.QueryInterface(id(0x4f447dba211ebd46, 0x69d500c7e42cd883), true) ==
          static_cast<GameEffects::ITeamInterface*>(&unit), "Unit Team");
    check(unit.QueryInterface(id(0x4ded5cf88c5f89f4, 0x4b512f1cbcdcc4a5), true) ==
          static_cast<GameEffects::IGameInterface*>(&unit), "Unit Game");
    check(!unit.QueryInterface(unit.GetTypeId(), false), "Unit unsupported");
    check(unit.IsTemporary() == false, "Unit IsTemporary");
    check(unit.GetUnitSubType() == 3, "Unit GetUnitSubType");
    check(unit.GetUnitSubValue() == -2, "Unit GetUnitSubValue");
    check(unit.IsFixedLocation() == false, "Unit IsFixedLocation");
    improvement.reference.city.SetID(UINT32_MAX);
    check(!improvement.QueryInterface(city_id, true) && reports.empty(), "missing city is a supported null view");
    shared(player);
    shared(district);
    check(district.QueryInterface(city_id, true) == static_cast<ev::CityInterface*>(&district) &&
          district.QueryInterface(district_id, true) == static_cast<GameEffects::IDistrictInterface*>(&district) &&
          district.QueryInterface(plot_id, true) == static_cast<GameEffects::IPlotInterface*>(&district),
          "district-specific views");
    check(!player.QueryInterface(city_id, false) && !district.QueryInterface({}, false) && reports.empty(),
          "quiet unsupported queries");
    check(!player.QueryInterface(city_id, true) && !district.QueryInterface(district.GetTypeId(), true) &&
          reports == std::vector<const GameEffects::Objects::ModifierObject*>{&player, &district}, "reported queries");
}
} // namespace

int main() {
    city_level();
    promotion_requirement();
    player_owners();
    object_lifetimes();
    component_owners();
    player_improvement();
    object_names_and_order();
    other_owners();
    live_owners();
    interface_queries();
}


// XP2 test 0x23e88a0 Belief::ToString

// XP2 test 0x23e9140 City::ToString

// XP2 test 0x23ea250 District::ToString

// XP2 test 0x23ecc60 Improvement::ToString

// XP2 test 0x23ed8c0 Player::ToString

// XP2 test 0x23efaf0 Team::ToString

// XP2 test 0x23f0f20 Unit::ToString
