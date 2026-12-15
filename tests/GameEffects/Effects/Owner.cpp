#include "DefinitionContext.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GovernorEffectFixture.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AssignDistrictProperty.hpp"
#include "GameEffects/Effects/AssignGameProperty.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/AssignUnitProperty.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameEffects/ExternalTypes.hpp"

#include <cstring>

namespace {
using namespace Simulation::Modifiers;

Simulation::Modifiers::Definition arguments(ModifierArguments values) {
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->arguments = std::move(values);
    return def;
}

template<class T>
T number(const Data::TypedVariant& value) {
    T out{};
    check(value.flags == 0x21000001 && value.element_size == 4 && value.bytes.size() == 4,
          "player numeric owned array");
    std::memcpy(&out, value.bytes.data(), sizeof(out));
    return out;
}

template<class Effect, class Target, class Bindings>
void properties(Effect& effect, Target& target, Bindings& bindings, const Simulation::Modifiers::Object& subject) {
    const auto key = GameCore::Utilities::MakeHash("example");
    const auto& map = target.GetDynamicProperties();
    check(&target.EditDynamicProperties() == &map, "live map identity");
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    auto initialize = [&](const Definition& definition) {
        if constexpr (std::is_same_v<Target, GameCore::Unit::Instance> || std::is_same_v<Target, GameCore::District::Instance> ||
                      std::is_same_v<Effect, GameEffects::Effects::AssignGameProperty>)
            return effect.Initialize({game, std::make_shared<DefinitionRef>(definition), subject});
        else return effect.Initialize(definition);
    };
    auto&& reference = [&]() -> decltype(auto) {
        if constexpr (std::is_same_v<Effect, GameEffects::Effects::AssignGameProperty>)
            return GameCore::Context::Globals::EditGame();
        else if constexpr (std::is_same_v<Target, GameCore::Unit::Instance> ||
                           std::is_same_v<Target, GameCore::District::Instance>) return &target;
        else return (target);
    }();
    check(initialize(arguments({})) && !effect.Apply(reference) && effect.Remove(reference) && map.empty(),
          "absent arguments and missing removal key");
    check(initialize(arguments({{"Value", "word"}})) && effect.Apply(reference) &&
          map.contains(GameCore::Utilities::MakeHash("")) && effect.Remove(reference), "missing key hashes empty string");
    check(initialize(arguments({{"Key", "example"}, {"Value", "-12"}, {"RemoveValue", "9.8"}})) &&
          effect.Apply(reference) && map.at(key).type == 2, "integer apply");
    const auto integer = [&] {
        if constexpr (std::is_same_v<Target, GameCore::Player::Instance>) return number<int>(map.at(key));
        else return map.at(key).AsInt();
    };
    check(integer() == -12 && effect.Remove(reference) && integer() == 9, "stoi replacement truncates suffix");
    check(initialize(arguments({{"Key", "example"}, {"Value", ".25"}, {"RemoveValue", "-7"}})) &&
          effect.Apply(reference) && map.at(key).type == 4, "float apply");
    const auto decimal = [&] {
        if constexpr (std::is_same_v<Target, GameCore::Player::Instance>) return number<float>(map.at(key));
        else return float(map.at(key));
    };
    check(decimal() == .25f && effect.Remove(reference) && decimal() == -7.f, "float remove keeps original type");
    const std::string text(36, 't');
    check(initialize(arguments({{"Key", "example"}, {"Value", text}, {"RemoveValue", "123"}})) &&
          effect.Apply(reference) && map.at(key).AsString() == text && effect.Remove(reference) &&
          std::string_view(map.at(key).AsString()) == "123" && map.at(key).GetElementCount() == 37,
          "string replacement copies terminator and keeps the allocated length");
    check(initialize(arguments({{"Key", "example"}, {"Value", "nUlLify"}, {"RemoveValue", "2"}})) &&
          !effect.Apply(reference) && !effect.Remove(reference) &&
          std::string_view(map.at(key).AsString()) == "123", "null prefix leaves the value alone");
    auto factory = [&]() -> std::optional<Simulation::Modifiers::EffectFactory> {
        if constexpr (std::is_same_v<Target, GameCore::Unit::Instance> || std::is_same_v<Target, GameCore::District::Instance> ||
                      std::is_same_v<Effect, GameEffects::Effects::AssignGameProperty>) {
            ModifierRegistry registry;
            BindFactory(registry, game, std::make_shared<GameEffects::Factories::EffectFactory<Effect>>());
            return *registry.effects.at(0);
        } else return bindings.Factory(3, effect.GetTypeName());
    }();
    auto def = arguments({{"Key", "example"}, {"Value", "first"}, {"Value", "second"}});
    check(factory && factory->validate(def) == 0, "factory validation");
    auto bound = factory->create(def, subject);
    check(bound && !bound->apply({}, 0) && !bound->remove({}, 0) &&
          bound->apply(subject, 0) && std::string_view(map.at(key).AsString()) == "first" &&
          bound->remove(subject, 0) && !map.contains(key) && bound->remove(subject, 0),
          "factory dispatch, first matching argument, erase and absent erase");
}

void property_effects() {
    OwnerFixture f;
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    init::MinorCivBonuses bonuses;
    AttachmentBindings bindings{nullptr, f.grants, bonuses, {}, {}};
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    WorldBindings world{f.b, climate};
    for (auto name : {"EFFECT_ADJUST_ACCUMULATING_BONUS", "EFFECT_ADJUST_BONUS_RATE",
                      "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION",
                      "EFFECT_ADJUST_VALID_FEATURES_WONDERS", "EFFECT_CITY_REMOVE_OTHER_RELIGIONS"}) {
        auto factory = world.Factory(3, name);
        check(factory.has_value(), "economic effect registration");
        auto effect = factory->create(arguments({}), {});
        check(effect && !effect->apply({}, 0) && !effect->remove({}, 0), "economic effect subject guard");
    }
    auto& player = f.game.players[0];
    std::set<const py::PropertyMap*> dirty;
    player.dirty_properties = &dirty;
    GameEffects::Effects::AssignCityProperty city;
    GameEffects::Effects::AssignDistrictProperty district;
    GameEffects::Effects::AssignUnitProperty unit;
    GameEffects::Effects::AssignPlayerProperty owner(world);
    GameEffects::Effects::AssignGameProperty game;
    check(city.Initialize(arguments({})) && !city.Apply(f.city) &&
          std::ranges::any_of(f.city.archive.variables, [&](const auto& variable) {
              return variable.value == &f.city.GetDynamicProperties() && variable.dirty;
          }), "city edited before null check");
    check(owner.Initialize(arguments({})) && !owner.Apply(player) &&
          dirty.contains(&player.GetDynamicProperties()), "player edited before null check");
    properties(city, f.city, bindings, f.objects.MakeObject(&f.city));
    properties(district, *f.district.native, bindings, f.objects.MakeObject(f.district.native));
    properties(unit, f.unit, bindings, f.objects.MakeObject(&f.unit));
    properties(owner, player, world, f.objects.MakeObject(&player));
    auto* context = GameCore::Context::Globals::ms_pkCurrentContext;
    Simulation::Test::DefinitionContext live{f.game};
    GameCore::Game::Instance active;
    auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
    properties(game, f.game, world, ev::MakeGameObject(f.objects, 0, 0));
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
    GameCore::Context::Globals::ms_pkCurrentContext = context;
    player.dirty_properties = nullptr;
    int out = 5;
    check(GameEffects::LexicalConversion::Convert(" -021.5", out) && out == -21, "decimal stoi");
    bool invalid = false;
    try { GameEffects::LexicalConversion::Convert("-", out); }
    catch (const std::invalid_argument&) { invalid = true; }
    check(invalid && out == -21, "invalid integer propagates before assignment");
}

struct Belief final : GameEffects::Effects::BeliefEffect {
    using Reference = GameEffects::BeliefReference;
    bool Apply(Reference value) override { return value == Reference{GameCore::BeliefTypes(2), {GameCore::PlayerTypes(0), GameCore::ReligionTypes(3)}}; }
};

struct District final : GameEffects::Effects::DistrictEffect {
    GameEffects::DistrictReference expected{};
    bool Apply(GameEffects::DistrictReference district) override { return district == expected; }
};

struct Alliance final : GameEffects::Effects::AllianceEffect {
    GameCore::Player::Instance* first = nullptr;
    GameCore::Player::Instance* second = nullptr;
    bool Apply(GameEffects::PlayerReference a, GameEffects::PlayerReference b) override {
        return a == first && b == second;
    }
    bool Remove(GameEffects::PlayerReference a, GameEffects::PlayerReference b) override { return Apply(a, b); }
};

struct Route final : GameEffects::Effects::TradeRouteEffect {
    GameCore::Trade::Route* expected{};
    bool Apply(GameCore::Trade::Route& route) override { return &route == expected; }
    bool Remove(GameCore::Trade::Route& route) override { return &route == expected; }
};

void dispatch(Simulation::Modifiers::ObjectEffectAdapter& effect, const Simulation::Modifiers::Object& owner, bool removable = true) {
    check(effect.Apply(owner) && effect.Remove(owner) == removable, "dispatch to typed owner");
    auto wrong = std::make_shared<GameEffects::Objects::ModifierObject>(7);
    check(!effect.Apply(wrong) && !effect.Remove(wrong), "unsupported owner");
}

void missing(Simulation::Modifiers::ObjectEffectAdapter& effect, const Simulation::Modifiers::Object& owner) {
    check(!effect.Apply(owner) && !effect.Remove(owner), "owner no longer present");
}
}

void CheckAdjustAccumulatingBonus();
void CheckAdjustActiveBuildingProduction();
void CheckAdjustBonusRate();
void CheckAdjustDistrictProperty();
void CheckAdjustValidFeaturesWonders();
void CheckCityRemoveOtherReligions();

int main() {
    CheckAdjustAccumulatingBonus();
    CheckAdjustActiveBuildingProduction();
    CheckAdjustBonusRate();
    CheckAdjustDistrictProperty();
    CheckAdjustValidFeaturesWonders();
    CheckCityRemoveOtherReligions();

    property_effects();
    OwnerFixture f;
    Belief belief;
    GameEffects::IModifierEffect& effect = belief;
    auto belief_subject = f.objects.MakeObject(2, 0, 3);
    check(effect.Apply(belief_subject, 1) && !effect.Remove(belief_subject, 1), "dispatch to typed belief and default removal");
    check(!effect.Apply({}, 1) && !effect.Remove({}, 1), "missing belief subject");
    f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
    District district;
    static_assert(sizeof(GameEffects::Effects::DistrictEffect) == 8);
    district.expected = GameEffects::MakeDistrictReference(f.district.native);
    GameEffects::Effects::DistrictEffect& base = district;
    auto district_owner = f.objects.MakeObject(f.district.native);
    check(base.Apply(district_owner, 42) && !base.Remove(district_owner, 42) &&
          !base.Apply(f.objects.MakeObject(&f.city), 42) && !base.Apply({}, 42), "district editor and default removal");
    f.objects.district = {};
    check(!base.Apply(district_owner, 42) && !base.Remove(district_owner, 42), "expired district owner");

    Simulation::Test::DefinitionContext context{f.game};
    static_assert(sizeof(GameEffects::Effects::AllianceEffect) == 8);
    Alliance alliance;
    alliance.first = &f.game.players[0];
    alliance.second = &f.game.players[1];
    GameEffects::IModifierEffect& pairEffect = alliance;
    f.processor.players[1].valid = true;
    f.game.player_to_index[1] = 1;
    auto pair = std::make_shared<GameEffects::Objects::Alliance>(f.objects, Simulation::Modifiers::Collections::AllianceReference{1, 0, 4});
    check(pairEffect.Apply(pair, 1) && pairEffect.Remove(pair, 1), "typed alliance pair");
    check(!pairEffect.Apply({}, 1) && !pairEffect.Remove(belief_subject, 1), "missing alliance interface");
    f.processor.players[1].valid = false;
    check(!pairEffect.Apply(pair, 1) && !pairEffect.Remove(pair, 1), "missing second player");
    f.processor.players[1].valid = true;
    f.game.player_to_index[0] = -1;
    check(!pairEffect.Apply(pair, 1) && !pairEffect.Remove(pair, 1), "invalid first player");
    f.game.player_to_index[0] = 0;

    Route route;
    static_assert(sizeof(GameEffects::Effects::TradeRouteEffect) == 8);
    GameEffects::Instance route_effects{f.objects.pool};
    GameEffects::IModifierEffect& dispatch_route = route;
    check(dispatch_route.Initialize({route_effects, {}, {}}), "route base accepts empty parameters");
    GameCore::Trade::Manager routes(f.map);
    const Trade::CityID start{0, 7}, end{1, 9};
    GameCore::Trade::Route entry;
    entry.Initialize(4, 12, {}, start, end, 6);
    routes.graph.AddPath(start, end, {0, 1});
    routes.graph.AddRoute(start, end, entry);
    route.expected = routes.EditRoute(start, end);
    auto link = std::make_shared<GameEffects::Objects::TradeRoute>(f.objects, routes, start, end);
    check(dispatch_route.Apply(link, 1) && dispatch_route.Remove(link, 1) &&
          !dispatch_route.Apply(pair, 1) && !dispatch_route.Remove({}, 1), "typed trade route dispatch");
    GameCore::Trade::CityRouteInfo removed;
    routes.graph.RemoveRouteByCityPair(start, end, removed);
    check(!dispatch_route.Apply(link, 1) && !dispatch_route.Remove(link, 1), "expired route subject");

    GameCore::Player::CulturalIdentity player{.id = 0};
    Identity::Context world{.map = &f.map};
    Governors::Rules rules;
    GameCore::Player::Governors manager{player, world, rules, {}};
    auto& governor = *manager.Add();
    governor.owner = 0;
    Simulation::Test::GovernorEffectFixture effects(manager, governor);
    auto product = effects.Create<GameEffects::Effects::AdjustGovernorAlliancePoints>("3");
    check(product->GovernorEffect::Initialize({effects.game, {}, effects.subject}), "base ignores parameters");
    check(product->Apply(effects.subject, 6) && governor.GetAlliancePoints() == 3, "live governor editor");
    player.id = 1;
    check(!product->Apply(effects.subject, 6) && !product->Remove(effects.subject, 6) &&
          governor.GetAlliancePoints() == 3, "stale governor rejects both calls");
    player.id = 0;
    check(product->Remove(effects.subject, 6) && governor.GetAlliancePoints() == 0, "resolve again on removal");
    std::weak_ptr<GameEffects::IModifierObject> subject = effects.subject;
    effects.subject.reset();
    check(subject.expired(), "product does not retain its governor");
}
