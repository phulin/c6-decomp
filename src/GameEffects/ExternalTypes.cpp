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

// Linux XP2 RVA 0x23ddae0
Object MakeGameObject(Objects& objects, Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Game>(objects, subtype, value));
}

// Linux XP2 RVA 0x23ddea0
Object MakeCongressObject(Objects& objects) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Congress>(objects));
}

// Linux XP2 RVA 0x233ef40
Object MakeObject(Objects& objects, Id team) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Team>(objects, team));
}

// Linux XP2 RVA 0x2341a20
Object MakeObject(Objects& objects, const GameEffects::ImprovementReference& key) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Improvement>(objects, key));
}

// Linux XP2 RVA 0x239e330
Object MakeObject(Objects& objects, const Collections::AllianceReference& key) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Alliance>(objects, key));
}

// Linux XP2 RVA 0x239f940
Object MakeObject(Objects& objects, GameCore::Player::Governors& manager, const GameCore::Governor::Instance* governor,
                  Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Governor>(manager, governor, subtype, value));
}

// Linux XP2 RVA 0x23dde90
Object MakeObject(Objects& objects, const Congress::EmergencyStore& store, GameCore::City::CManager cities,
                  Congress::EmergencyStore::Key key) {
    return objects.pool.Share(std::make_shared<GameEffects::Objects::Emergency>(objects, store, cities, key));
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
        return objects.pool.Share(std::make_shared<GameEffects::Objects::TradeRoute>(objects, manager, route));
    };
    routes.by_city = [&objects, &manager](Trade::CityID from, Trade::CityID to) {
        return objects.pool.Share(std::make_shared<GameEffects::Objects::TradeRoute>(objects, manager, from, to));
    };
    routes.potential = [&objects, &manager](Trade::CityID from, Trade::CityID to) {
        return objects.pool.Share(std::make_shared<GameEffects::Objects::PotentialTradeRoute>(objects, manager, from, to));
    };
}

} // namespace Simulation::Modifiers::Events
