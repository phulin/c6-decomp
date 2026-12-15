#include "ConstructionFixture.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/Requirements/Trade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Trade;
namespace req = Simulation::Requirements;
namespace mods = Simulation::Modifiers;
constexpr CityID home{0, 4}, other{1, 4}, third{2, 5};

void check(bool value, const char* msg) {
    if (!value) throw std::runtime_error(msg);
}

struct Fixture {
    GameCore::Map::IInstance map{5, 1, false, false};
    GameCore::Trade::Manager game{map};
    RouteSignals signals;
    GameCore::Trade::Route route{};
    std::optional<RouteQueries::Alliance> pair{{1, 0}};
    mods::Object context = std::make_shared<GameEffects::Objects::ModifierObject>(1);
    mods::Object subject = std::make_shared<GameEffects::Objects::ModifierObject>(2);
    req::Parameters args{std::make_shared<GameEffects::SimpleRequirementDefinition>(), context, subject};
    RouteQueries query{game, signals,
        [&](auto obj) { return obj == context ? pair : std::nullopt; },
        [&](auto obj) { return obj == subject ? &game.cities.front() : nullptr; }};

    Fixture() {
        game.cities = {{home, 0}, {other, 2}, {third, 4}};
        game.players[0].capacity = 2;
        game.players[0].met.insert(1);
        game.players[0].revealed = {0, 1, 2};
        game.players[1].city_state = true;
        game.players[1].major = false;
        game.players[0].units.push_back({{0, 8}, 0});
        game.effects.started = [&](const GameCore::Trade::Route& r) { signals.started.Emit(r.origin, r.destination); };
        game.effects.ended = [&](const GameCore::Trade::Route& r, bool) { signals.ended.Emit(r.destination.owner, r.origin); };
        game.base_range = 4;
        route.origin = home;
        route.destination = other;
    }
};

struct RouteFixture : Fixture {
    Simulation::Test::ConstructionFixture world;
    GameCore::Map::Player::Visibility::Manager sight{world.game};
    Simulation::Harvest::World harvest{world.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world.world};
    GameCore::Map::Instance live{world.map, terrain};
    mods::Events::Objects objects{world.cities, world.yields, {}};
    Simulation::Congress::EmergencyStore store;
    GameEffects::Instance effects{objects.pool};
    mods::Object alliance = std::make_shared<GameEffects::Objects::Alliance>(
        objects, mods::Collections::AllianceReference{1, 0, 4});
    mods::Object event = std::make_shared<GameEffects::Objects::Emergency>(
        objects, store, GameCore::City::CManager{live}, Simulation::Congress::EmergencyStore::Key{1, 7, 5});
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> def =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();

    RouteFixture() {
        for (int id : {0, 1}) {
            world.game.player_to_index[id] = world.game.players[id].id = id;
            world.game.turn_state(id).valid = true;
        }
        world.config.slots[1].level = Simulation::Religion::minor_level;
        store.entries.emplace_back(1, 7, 5).members = {0, 2};
    }
    mods::Object preview(CityID from, CityID to) {
        return std::make_shared<GameEffects::Objects::PotentialTradeRoute>(objects, game, from, to);
    }
};

void constants() {
    RouteFixture f;
    GameEffects::Requirements::TradeRouteBetweenAllianceMembers alliance;
    GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget target;
    GameEffects::Requirements::TradeRouteBetweenEmergencyMembers members;
    GameEffects::Requirements::TradeRouteDestinationIsCityState minor;
    GameEffects::RequirementParameters args{f.effects, f.def, f.event, f.preview(home, other)};
    auto evaluate = [&](bool allies, bool involves_target, bool both_members, bool city_state) {
        args.Context = f.alliance;
        check(alliance.Initialize(args) && alliance.IsMet() == allies, "alliance endpoints");
        args.Context = f.event;
        check(target.Initialize(args) && target.IsMet() == involves_target, "target endpoint");
        check(members.Initialize(args) && members.IsMet() == both_members, "non-target members");
        check(minor.Initialize(args) && minor.IsMet() == city_state, "minor destination");
    };
    evaluate(true, true, false, true);
    auto inverse = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    inverse->inverse = true;
    req::Leaf captured = std::make_shared<GameEffects::Requirements::TradeRouteDestinationIsCityState>();
    check(captured->Initialize({f.effects, inverse, f.event, args.Subject}) && !captured->IsActive() &&
          captured->GetState() == GameEffects::NeverMet, "constant route evaluated with inversion");
    args.Subject = f.preview(other, home);
    check(captured->GetState() == GameEffects::NeverMet &&
          captured->Initialize({f.effects, inverse, f.event, args.Subject}) &&
          captured->GetState() == GameEffects::AlwaysMet, "snapshot changes only on reinitialization");
    evaluate(true, true, false, false);
    args.Subject = f.preview(third, home);
    evaluate(false, false, true, false);
    args.Subject = f.preview(third, {2, 6});
    evaluate(false, false, false, false);
    args.Subject = f.preview({3, 7}, other);
    evaluate(false, false, false, true);
    f.store.entries.clear();
    args.Subject = f.preview(home, other);
    evaluate(true, false, false, true);
    args.Context.reset();
    args.Subject.reset();
    check(alliance.Initialize(args) && !alliance.IsMet() && members.Initialize(args) && !members.IsMet() &&
          target.Initialize(args) && !target.IsMet() && minor.Initialize(args) && !minor.IsMet(), "missing interfaces");
}

void alliance_city() {
    Fixture f;
    auto& g = f.game;
    GameEffects::Requirements::AllianceCityHasRouteBetweenAllies leaf{f.query};
    check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && f.signals.started.Empty() && f.signals.ended.Empty(),
          "fresh requirement has no route subscriptions");
    check(leaf.OnInitialize(f.args) && leaf.Initialize(f.args) && !leaf.IsMet(), "empty city");
    auto result = GameEffects::RequirementState::NotMet;
    leaf.CheckDestination(f.route, 0, result);
    check(result == GameEffects::RequirementState::NotMet, "wrong partner");
    leaf.CheckDestination(f.route, 1, result);
    check(result == GameEffects::RequirementState::Met, "matching destination");
    f.route.destination = {1, 999};
    result = GameEffects::RequirementState::NotMet;
    leaf.CheckDestination(f.route, 1, result);
    check(result == GameEffects::RequirementState::NotMet, "lost city");
    check(g.StartRoute(g.players[0].units.front(), home, other, -1) && leaf.IsMet() &&
          leaf.Test() == GameEffects::RequirementState::Met, "start signal reads active outgoing edge");
    f.pair = {{0, 1}};
    g.graph.EditEdge(home, other)->active = false;
    leaf.OnRouteChanged(third, 1);
    leaf.OnRouteAdded(home, third);
    check(leaf.IsMet(), "other city and player cannot invalidate");
    leaf.OnRouteEnded(1, home);
    check(!leaf.IsMet(), "matching end invalidates");
    g.graph.EditEdge(home, other)->active = true;
    leaf.OnRouteAdded(home, other);
    check(leaf.IsMet(), "matching added");
    g.CancelRoute(home, other);
    check(!leaf.IsMet(), "cancellation signal reads inactive edge");
    f.pair.reset();
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "missing alliance");
}

void registration() {
    RouteFixture f;
    auto& registry = f.effects.GetRequirementSystem();
    using namespace GameEffects::Requirements;
    const auto register_leaf = [&]<class T>(mods::Object context, mods::Object subject, bool met) {
        const std::string name(T::GetTypeName());
        const auto type = GameCore::Utilities::MakeHash(name.c_str());
        check(f.query.Register(registry, type, name), "register stock type");
        if constexpr (std::is_default_constructible_v<T>) {
            Simulation::Test::CheckFreshRequirement(T{});
            check(registry.library.GetRequirementFactoryByType(type) && !registry.leaf_types.contains(type),
                  "native route factory");
        } else {
            check(registry.leaf_types.contains(type), "event route factory");
        }
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>(name, type);
        registry.AddRequirementDefinition(definition);
        auto leaf = registry.GetRequirement(context, subject, name);
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->IsMet() == met &&
              registry.GetRequirement(context, subject, name) == leaf, "registry leaf evaluation");
        std::weak_ptr<GameEffects::IRequirement> weak = leaf;
        leaf.reset();
        check(weak.expired() && f.signals.started.Empty() && f.signals.ended.Empty(), "no retained route subscribers");
    };
    const auto preview = f.preview(home, other);
    register_leaf.operator()<AllianceCityHasRouteBetweenAllies>(f.context, f.subject, false);
    register_leaf.operator()<TradeRouteBetweenAllianceMembers>(f.alliance, preview, true);
    register_leaf.operator()<TradeRouteBetweenEmergencyMemberAndTarget>(f.event, preview, true);
    register_leaf.operator()<TradeRouteBetweenEmergencyMembers>(f.event, preview, false);
    register_leaf.operator()<TradeRouteDestinationIsCityState>(f.event, preview, true);
    const auto size = registry.leaf_types.size();
    check(!f.query.Register(registry, 9, "unknown") && registry.leaf_types.size() == size &&
          !registry.leaf_types.contains(9) && !registry.library.GetRequirementFactoryByType(9), "unknown registration");
}
} // namespace

int main() {
    try {
        constants();
        alliance_city();
        registration();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
