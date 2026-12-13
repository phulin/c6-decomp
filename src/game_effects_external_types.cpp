#include "c6/game_effects_external_types.hpp"

#include "c6/game_effects_objects_alliance.hpp"
#include "c6/game_effects_objects_congress.hpp"
#include "c6/game_effects_objects_emergency.hpp"
#include "c6/game_effects_objects_game.hpp"
#include "c6/game_effects_objects_potential_trade_route.hpp"
#include "c6/governor_effects.hpp"
#include "c6/trade_collections.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::PlotGoodyHutReference
// XP2 pending 0x23de1d0
GameEffects::PlotGoodyHutReference::PlotGoodyHutReference() {
    throw "TODO: reconstruct 0x23de1d0";
}
// XP2 pending 0x23de1e0
GameEffects::PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    throw "TODO: reconstruct 0x23de1e0";
}
// XP2 pending 0x242f410
GameEffects::PlotGoodyHutReference GameEffects::PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility) {
    throw "TODO: reconstruct 0x242f410";
}
// XP2 pending 0x23de1f0
bool GameEffects::PlotGoodyHutReference::operator==(const GameEffects::PlotGoodyHutReference & other) const {
    throw "TODO: reconstruct 0x23de1f0";
}
// XP2 pending 0x23de210
bool GameEffects::PlotGoodyHutReference::operator<(const GameEffects::PlotGoodyHutReference & other) const {
    throw "TODO: reconstruct 0x23de210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::UnitGoodyHutReference
// XP2 pending 0x23de160
GameEffects::UnitGoodyHutReference::UnitGoodyHutReference() {
    throw "TODO: reconstruct 0x23de160";
}
// XP2 pending 0x23de170
GameEffects::UnitGoodyHutReference::UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody) {
    throw "TODO: reconstruct 0x23de170";
}
// XP2 pending 0x242f330
GameEffects::UnitGoodyHutReference GameEffects::UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility) {
    throw "TODO: reconstruct 0x242f330";
}
// XP2 pending 0x23de180
bool GameEffects::UnitGoodyHutReference::operator==(const GameEffects::UnitGoodyHutReference & other) const {
    throw "TODO: reconstruct 0x23de180";
}
// XP2 pending 0x23de1a0
bool GameEffects::UnitGoodyHutReference::operator<(const GameEffects::UnitGoodyHutReference & other) const {
    throw "TODO: reconstruct 0x23de1a0";
}
#endif // XP2 scaffold
