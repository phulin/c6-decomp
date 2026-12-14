#include "GameEffects/ExternalTypes.hpp"

#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Collections/Trade.hpp"

#include <stdexcept>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23ddae0
Object MakeGameObject(Objects& objects, Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<GameObject>(objects, subtype, value));
}

// Linux XP2 RVA 0x23ddea0
Object MakeCongressObject(Objects& objects) {
    return objects.pool.Share(std::make_shared<CongressObject>(objects));
}

// Linux XP2 RVA 0x233ef40
Object MakeObject(Objects& objects, Id team) {
    return objects.pool.Share(std::make_shared<TeamObject>(objects, team));
}

// Linux XP2 RVA 0x2341a20
Object MakeObject(Objects& objects, const ImprovementReference& key) {
    return objects.pool.Share(std::make_shared<ImprovementObject>(objects, key));
}

// Linux XP2 RVA 0x239e330
Object MakeObject(Objects& objects, const collections::AllianceReference& key) {
    return objects.pool.Share(std::make_shared<AllianceObject>(objects, key));
}

// Linux XP2 RVA 0x239f940
Object MakeObject(Objects& objects, governors::Governors& manager, const governors::Instance* governor,
                  Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<governors::GovernorObject>(manager, governor, subtype, value));
}

// Linux XP2 RVA 0x23dde90
Object MakeObject(Objects& objects, const congress::EmergencyStore& store, map::CityManager cities,
                  congress::EmergencyStore::Key key) {
    return objects.pool.Share(std::make_shared<EmergencyObject>(objects, store, cities, key));
}

// Linux XP2 RVA 0x2938ea0
congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start) {
    return {target, type, start};
}

void BindCongressObjects(EventRules& rules, congress::Manager& manager) {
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

void BindRouteObjects(Objects& objects, collections::TradeRoster& routes, trade::Manager& manager) {
    if (&routes.game != &manager) throw std::invalid_argument("inconsistent trade managers");
    routes.groups.alliance_object = [&objects](collections::AllianceReference key) {
        return MakeObject(objects, key);
    };
    routes.active = [&objects, &manager](const trade::Route& route) {
        return objects.pool.Share(std::make_shared<TradeRouteObject>(objects, manager, route));
    };
    routes.by_city = [&objects, &manager](trade::CityID from, trade::CityID to) {
        return objects.pool.Share(std::make_shared<TradeRouteObject>(objects, manager, from, to));
    };
    routes.potential = [&objects, &manager](trade::CityID from, trade::CityID to) {
        return objects.pool.Share(std::make_shared<PotentialTradeRouteObject>(objects, manager, from, to));
    };
}

} // namespace c6::modifiers::events
