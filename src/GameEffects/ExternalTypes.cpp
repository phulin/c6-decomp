#include "GameEffects/DefaultMakeObject.hpp"
#include "GameEffects/ExternalTypes.hpp"

#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Collections/Trade.hpp"

#include <stdexcept>

namespace Simulation::Modifiers::Events {

thread_local ObjectScope* ObjectScope::current = nullptr;

ObjectScope::ObjectScope(Objects& owner) : objects(owner), previous(std::exchange(current, this)) {}

ObjectScope::ObjectScope(Objects& owner, GameCore::Trade::Manager& manager) : ObjectScope(owner) {
    routes = &manager;
}

ObjectScope::ObjectScope(Objects& owner, GameCore::Player::Governors& manager) : ObjectScope(owner) {
    governors = &manager;
}

ObjectScope::ObjectScope(Objects& owner, const Congress::EmergencyStore& store, GameCore::City::CManager& manager)
    : ObjectScope(owner) {
    emergencies = &store;
    cities = &manager;
}

ObjectScope::~ObjectScope() { current = previous; }

ObjectScope& ObjectScope::Current() {
    if (!current) throw std::logic_error("no GameEffects object pool bound");
    return *current;
}

std::tuple<Objects&, int, int> ObjectScope::Arguments(GameEffects::GameSubType type, int value) const {
    return {objects, int(type), value};
}

std::tuple<Objects&, int> ObjectScope::Arguments(GameCore::TeamTypes team) const {
    return {objects, int(team)};
}

std::tuple<Objects&, BeliefReference> ObjectScope::Arguments(const GameEffects::BeliefReference& key) const {
    const auto& [belief, religion] = key;
    return {objects, BeliefReference{int(belief), {int(std::get<0>(religion)), int(std::get<1>(religion))}}};
}

std::tuple<Objects&, Collections::AllianceReference> ObjectScope::Arguments(const GameEffects::AllianceReference& key) const {
    const auto& [first, second, type] = key;
    return {objects, Collections::AllianceReference{int(first), int(second), int(type)}};
}

std::tuple<Objects&, const Congress::EmergencyStore&, GameCore::City::CManager&, Congress::EmergencyStore::Key>
ObjectScope::Arguments(const GameEffects::EmergencyReference& key) const {
    if (!emergencies) throw std::logic_error("unbound emergency store");
    const auto& [player, type, start] = key;
    return {objects, *emergencies, *cities, Congress::EmergencyStore::Key{int(player), int(type), start}};
}

std::tuple<GameCore::Player::Governors&, const GameCore::Governor::Instance*, int, int>
ObjectScope::Arguments(const GameCore::Governor::Instance* governor, GameEffects::GovernorSubType type, int value) const {
    if (!governors) throw std::logic_error("unbound governors");
    return {*governors, governor, int(type), value};
}

std::tuple<Objects&, GameCore::Trade::Manager&, const GameCore::Trade::Route&>
ObjectScope::Arguments(const GameCore::Trade::Route* route) const {
    if (!routes || !route) throw std::logic_error("unbound trade route");
    return {objects, *routes, *route};
}

std::tuple<Objects&, GameCore::Trade::Manager&, WorkerCityID, WorkerCityID>
ObjectScope::Arguments(const GameCore::Player::CityID& from, const GameCore::Player::CityID& to) const {
    if (!routes) throw std::logic_error("unbound trade manager");
    return {objects, *routes, WorkerCityID{int(from.GetOwner()), from.GetID()}, WorkerCityID{int(to.GetOwner()), to.GetID()}};
}

// Linux XP2 RVA 0x23ddae0
Object MakeGameObject(Objects& objects, Id subtype, Id value) {
    return ObjectScope(objects).Make<GameEffects::Objects::Game>(GameEffects::GameSubType(subtype), value);
}

// Linux XP2 RVA 0x23ddea0
Object MakeCongressObject(Objects& objects) {
    return ObjectScope(objects).Make<GameEffects::Objects::Congress>();
}

// Linux XP2 RVA 0x233ef40
Object MakeObject(Objects& objects, Id team) {
    return ObjectScope(objects).Make<GameEffects::Objects::Team>(GameCore::TeamTypes(team));
}

// Linux XP2 RVA 0x2341a20
Object MakeObject(Objects& objects, const GameEffects::ImprovementReference& key) {
    return ObjectScope(objects).Make<GameEffects::Objects::Improvement>(key);
}

// Linux XP2 RVA 0x239e330
Object MakeObject(Objects& objects, const Collections::AllianceReference& key) {
    return ObjectScope(objects).Make<GameEffects::Objects::Alliance>(
        GameEffects::AllianceReference{GameCore::PlayerTypes(key.first), GameCore::PlayerTypes(key.second), GameCore::AllianceTypes(key.type)});
}

// Linux XP2 RVA 0x239f940
Object MakeObject(Objects& objects, GameCore::Player::Governors& manager, const GameCore::Governor::Instance* governor,
                  Id subtype, Id value) {
    return ObjectScope(objects, manager).Make<GameEffects::Objects::Governor>(governor, GameEffects::GovernorSubType(subtype), value);
}

// Linux XP2 RVA 0x23dde90
Object MakeObject(Objects& objects, const Congress::EmergencyStore& store, GameCore::City::CManager cities,
                  Congress::EmergencyStore::Key key) {
    return ObjectScope(objects, store, cities).Make<GameEffects::Objects::Emergency>(
        GameEffects::EmergencyReference{GameCore::PlayerTypes(std::get<0>(key)), GameCore::EmergencyTypes(std::get<1>(key)), std::get<2>(key)});
}

// Linux XP2 RVA 0x2938ea0
Congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start) {
    return {target, type, start};
}

void BindCongressObjects(EventRules& rules, GameCore::Congress::Manager& manager) {
    auto& objects = rules.objects;
    auto& system = rules.system;
    manager.attach_modifier = [&objects, &system](const std::string& name, const char* key,
                                                 const std::string& value, bool activate) {
        system.AttachModifier(MakeCongressObject(objects), name,
                              ModifierArguments{{key ? key : "", value}}, activate);
    };
    manager.destroy_congress_object = [&objects, &system] {
        system.ObjectDestroyed(MakeCongressObject(objects));
    };
}

void BindRouteObjects(Objects& objects, Collections::TradeRoster& routes, GameCore::Trade::Manager& manager) {
    if (&routes.game != &manager) throw std::invalid_argument("inconsistent trade managers");
    routes.groups.alliance_object = [&objects](Collections::AllianceReference key) {
        return MakeObject(objects, key);
    };
    routes.active = [&objects, &manager](const GameCore::Trade::Route& route) {
        return ObjectScope(objects, manager).Make<GameEffects::Objects::TradeRoute>(&route);
    };
    routes.by_city = [&objects, &manager](Trade::CityID from, Trade::CityID to) {
        return ObjectScope(objects, manager).Make<GameEffects::Objects::TradeRoute>(
            GameCore::Player::CityID(GameCore::PlayerTypes(from.owner), from.id),
            GameCore::Player::CityID(GameCore::PlayerTypes(to.owner), to.id));
    };
    routes.potential = [&objects, &manager](Trade::CityID from, Trade::CityID to) {
        return ObjectScope(objects, manager).Make<GameEffects::Objects::PotentialTradeRoute>(
            GameCore::Player::CityID(GameCore::PlayerTypes(from.owner), from.id),
            GameCore::Player::CityID(GameCore::PlayerTypes(to.owner), to.id));
    };
}

} // namespace Simulation::Modifiers::Events
