#include "c6/modifiers/events/external_types.hpp"

#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/congress.hpp"
#include "c6/modifiers/events/objects/emergency.hpp"
#include "c6/modifiers/events/objects/game.hpp"
#include "c6/modifiers/events/objects/potential_trade_route.hpp"
#include "c6/governors/governor_effects.hpp"
#include "c6/modifiers/collections/trade.hpp"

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

void BindGameObjects(EventRules& rules) {
    rules.game_object = [&objects = rules.objects](Id subtype, Id value) {
        return MakeGameObject(objects, subtype, value);
    };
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

void BindAllianceObjects(Objects& objects, AllianceEffects& effects) {
    effects.make_object = [&objects](const collections::AllianceReference& key) {
        return MakeObject(objects, key);
    };
}

void BindRouteObjects(Objects& objects, collections::TradeRoster& routes, trade::Manager& manager) {
    if (&routes.game != &manager) throw std::invalid_argument("inconsistent trade managers");
    routes.groups.alliance = [](const Object& owner) -> std::optional<collections::AllianceReference> {
        if (auto* value = dynamic_cast<AllianceInterface*>(owner.get())) return value->GetAlliance();
        return {};
    };
    routes.groups.emergency = [](const Object& owner) -> std::optional<congress::EmergencyStore::Key> {
        if (auto* value = dynamic_cast<EmergencyInterface*>(owner.get())) return value->GetEmergency();
        return {};
    };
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
